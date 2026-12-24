// Sonic the Hedgehog's pad prompts drawn with Any360's glyph sets (Any360 docs/GLYPHS.md, section 4: this title's
// adapter, mechanism A).
//
// The game draws every pad prompt as a picture of its text: a message holds `$` where a button goes and its entry
// names the picture (picture(button_x)); the picture font xenon/text/picture.pft (text.arc) names, for each picture,
// a rectangle of one texture, text/fontpicture.dds (256x128, DXT5): button_a, _b, _x, _y, _lb, _rb, _lt, _rt, _start
// and _back. Each of those cells is redrawn, at 4x, with the glyph of what the control is bound to on the pad in the
// player's hands (any360::gfx::GlyphPages, through texture patches: guest memory is not written). A swap of A and B
// puts B's glyph in the A cell; another family (PlayStation, Switch, keyboard) its own art.
//
// Sonicteam::TextFontPicture (vtable 0x8204E5D0, 0x80 bytes) loads a picture font in sub_8263CC40 (this, data, size):
// the .pft's bytes are kept at +0x64, the texture it names at +0x68 (a Sonicteam::SoX::Graphics::Xenon::TextureXenon,
// its D3D texture at +0x64, whose fetch constant is at +0x1C), the cells in a map at +0x74. Its destructor is
// sub_8263C648. Both are bound here: the loaded fonts are recorded, and a thread reads their cells and pages.
#include "glyph_adapter.h"

#include <bit>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/runtime.h>

#include "any360/gfx/glyph_pages.h"
#include "any360/gfx/texture_patches.h"
#include "any360/host/rexglue.h"
#include "picture_font.h"

#ifdef _WIN32
#include <windows.h>
#endif

REXCVAR_DEFINE_BOOL(sonic06_glyph_trace, false, "Kernel",
                    "Sonic: log the picture fonts' pages and the texture patch Any360 holds for each, every 2 s");

namespace sonic06 {
namespace {

// TextFontPicture: the .pft's bytes, the texture object.
constexpr uint32_t kPictureData = 0x64, kPictureTexture = 0x68;
// TextureXenon: its D3D texture. D3DBaseTexture: its fetch constant.
constexpr uint32_t kTextureD3d = 0x64, kFetch = 0x1C;
uint8_t* g_base = nullptr;

bool Readable(uint32_t address, uint32_t size) {
  if (!address || uint64_t(address) + size > 0x100000000ull) return false;
#ifdef _WIN32
  static thread_local uintptr_t ok_begin = 0, ok_end = 0;
  const uintptr_t p = reinterpret_cast<uintptr_t>(g_base + address);
  if (p >= ok_begin && p + size <= ok_end) return true;
  MEMORY_BASIC_INFORMATION info;
  if (!VirtualQuery(reinterpret_cast<void*>(p), &info, sizeof(info)) || info.State != MEM_COMMIT ||
      (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) || !info.Protect) {
    return false;
  }
  ok_begin = reinterpret_cast<uintptr_t>(info.BaseAddress);
  ok_end = ok_begin + info.RegionSize;
  return p + size <= ok_end;
#else
  return true;
#endif
}

bool Read32(uint32_t address, uint32_t& out) {
  if (!Readable(address, 4)) return false;
  uint32_t v;
  std::memcpy(&v, g_base + address, 4);
  out = std::byteswap(v);
  return true;
}

bool Read16(uint32_t address, uint16_t& out) {
  if (!Readable(address, 2)) return false;
  uint16_t v;
  std::memcpy(&v, g_base + address, 2);
  out = std::byteswap(v);
  return true;
}

uint32_t U32(uint32_t address) {
  uint32_t v = 0;
  Read32(address, v);
  return v;
}

std::string_view NameAt(uint32_t address) {
  if (!Readable(address, 32)) return {};
  const char* text = reinterpret_cast<const char*>(g_base + address);
  return std::string_view(text, strnlen(text, 32));
}

// A picture font's page and its button cells, or a page with no cells (not loaded, not a button font).
any360::gfx::GlyphPage ReadPicture(uint32_t picture) {
  any360::gfx::GlyphPage page;
  const uint32_t data = U32(picture + kPictureData);
  const uint32_t texture = U32(picture + kPictureTexture);
  const uint32_t d3d = texture ? U32(texture + kTextureD3d) : 0;
  if (!data || !d3d) return page;
  const uint32_t word1 = U32(d3d + kFetch + 4), word2 = U32(d3d + kFetch + 8);
  page.base = word1 & 0xFFFFF000u;
  page.width = (word2 & 0x1FFF) + 1;
  page.height = ((word2 >> 13) & 0x1FFF) + 1;
  if (!page.base) return page;
  std::vector<PictureCell> cells;
  if (!ReadPictureCells(data, page.width, page.height, Read32, Read16, NameAt, cells)) return page;
  for (const PictureCell& c : cells) {
    if (const auto control = PictureControl(c.name)) {
      page.cells.push_back({c.x, c.y, c.width, c.height, 0, *control, any360::gfx::GlyphCell::Form::kAsBound});
    }
  }
  return page;
}

bool SamePages(const std::vector<any360::gfx::GlyphPage>& a, const std::vector<any360::gfx::GlyphPage>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i].base != b[i].base || a[i].width != b[i].width || a[i].height != b[i].height ||
        a[i].cells.size() != b[i].cells.size())
      return false;
    for (size_t j = 0; j < a[i].cells.size(); ++j) {
      const auto &x = a[i].cells[j], &y = b[i].cells[j];
      if (x.x != y.x || x.y != y.y || x.width != y.width || x.height != y.height || x.control != y.control)
        return false;
    }
  }
  return true;
}

void TracePages(const std::set<uint32_t>& pictures) {
  for (uint32_t picture : pictures) {
    const uint32_t texture = U32(picture + kPictureTexture);
    const uint32_t d3d = texture ? U32(texture + kTextureD3d) : 0;
    uint32_t fetch[6] = {};
    for (uint32_t i = 0; d3d && i < 6; ++i) fetch[i] = U32(d3d + kFetch + 4 * i);
    const any360::gfx::GlyphPage page = ReadPicture(picture);
    const auto patch = page.base ? any360::gfx::TexturePatches::Global().Find(page.base & 0x1FFFFFFFu) : nullptr;
    REXLOG_INFO(
        "Sonic glyph trace: font {:08X} texture {:08X} d3d {:08X} fetch {:08X} {:08X} {:08X} {:08X} {:08X} {:08X}; page "
        "{:08X} {}x{} {} cells; patch {}",
        picture, texture, d3d, fetch[0], fetch[1], fetch[2], fetch[3], fetch[4], fetch[5], page.base, page.width,
        page.height, page.cells.size(),
        patch ? fmt::format("{}x{} scale {} {} regions version {}", patch->width, patch->height, patch->scale,
                            patch->regions.size(), patch->version)
              : std::string("none"));
  }
}

std::mutex g_mutex;
std::condition_variable g_wake;
std::set<uint32_t> g_pictures;  // the TextFontPicture objects loaded and not destroyed
bool g_stop = false;
std::thread g_thread;

void Run() {
  std::vector<any360::gfx::GlyphPage> shown;
  auto next_trace = std::chrono::steady_clock::now();
  std::unique_lock lock(g_mutex);
  while (!g_stop) {
    g_wake.wait_for(lock, std::chrono::milliseconds(500));
    if (g_stop) break;
    if (REXCVAR_GET(sonic06_glyph_trace) && std::chrono::steady_clock::now() >= next_trace) {
      next_trace = std::chrono::steady_clock::now() + std::chrono::seconds(2);
      TracePages(g_pictures);
    }
    std::vector<any360::gfx::GlyphPage> pages;
    for (uint32_t picture : g_pictures) {
      any360::gfx::GlyphPage page = ReadPicture(picture);
      if (page.cells.empty()) continue;
      bool seen = false;
      for (const auto& p : pages) seen |= p.base == page.base;
      if (!seen) pages.push_back(std::move(page));
    }
    if (SamePages(pages, shown)) continue;
    size_t cells = 0;
    for (const auto& p : pages) cells += p.cells.size();
    REXLOG_INFO("Sonic glyphs: {} picture cells on {} pages", cells, pages.size());
    shown = pages;
    any360::host::rexglue::SetGlyphPages(std::move(pages));
  }
}

}  // namespace

void StartGlyphAdapter() {
  rex::Runtime* runtime = rex::Runtime::instance();
  if (!runtime || !runtime->memory() || g_thread.joinable()) return;
  g_base = runtime->memory()->virtual_membase();
  g_stop = false;
  g_thread = std::thread(Run);
}

void StopGlyphAdapter() {
  {
    std::lock_guard lock(g_mutex);
    g_stop = true;
  }
  g_wake.notify_all();
  if (g_thread.joinable()) g_thread.join();
}

}  // namespace sonic06

// TextFontPicture's load (this, data, size; 1 when loaded): the title's own code, then the font recorded.
extern "C" void __imp__sub_8263CC40(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8263CC40(PPCContext& __restrict ctx, uint8_t* base) {
  const uint32_t picture = ctx.r3.u32;
  __imp__sub_8263CC40(ctx, base);
  if (ctx.r3.u32 == 1) {
    std::lock_guard lock(sonic06::g_mutex);
    sonic06::g_pictures.insert(picture);
  }
  sonic06::g_wake.notify_all();
}

// TextFontPicture's destructor (this, flags): the font forgotten, then the title's own code.
extern "C" void __imp__sub_8263C648(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8263C648(PPCContext& __restrict ctx, uint8_t* base) {
  {
    std::lock_guard lock(sonic06::g_mutex);
    sonic06::g_pictures.erase(ctx.r3.u32);
  }
  __imp__sub_8263C648(ctx, base);
}
