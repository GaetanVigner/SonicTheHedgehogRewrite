// picture_font.h against picture fonts laid out as the title's picture.pft is: BINA header, FNTP block at +0x20, the
// texture's name, ten button cells. Both forms of the block's fields: offsets (as on the disc) and addresses (as the
// title's reader fixes them up). Exit code 0 when every check passes.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

#include "picture_font.h"

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
  if (!ok) {
    std::printf("FAIL: %s\n", what);
    ++g_failures;
  }
}

struct Expected {
  const char* name;
  uint16_t x, y, w, h;
};
constexpr Expected kCells[] = {
    {"button_a", 0, 0, 28, 28},      {"button_b", 28, 0, 28, 28},      {"button_x", 56, 0, 28, 28},
    {"button_y", 84, 0, 28, 28},     {"button_lb", 112, 0, 53, 28},    {"button_lt", 56, 28, 55, 28},
    {"button_rb", 168, 0, 53, 28},   {"button_rt", 0, 28, 55, 28},     {"button_start", 112, 28, 28, 28},
    {"button_back", 140, 28, 28, 28},
};

// Guest memory at `base`: a big-endian image of a picture font, with its fields as offsets or as addresses.
struct Memory {
  uint32_t base = 0;
  std::vector<uint8_t> bytes;

  void Put32(uint32_t offset, uint32_t v) {
    for (int i = 0; i < 4; ++i) bytes[offset + i] = uint8_t(v >> (24 - 8 * i));
  }
  void Put16(uint32_t offset, uint16_t v) {
    bytes[offset] = uint8_t(v >> 8);
    bytes[offset + 1] = uint8_t(v);
  }
  bool U32(uint32_t address, uint32_t& out) const {
    if (address < base || address + 4 > base + bytes.size()) return false;
    const uint8_t* p = bytes.data() + (address - base);
    out = uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
    return true;
  }
  bool U16(uint32_t address, uint16_t& out) const {
    if (address < base || address + 2 > base + bytes.size()) return false;
    const uint8_t* p = bytes.data() + (address - base);
    out = uint16_t(p[0] << 8 | p[1]);
    return true;
  }
  std::string_view Name(uint32_t address) const {
    if (address < base || address >= base + bytes.size()) return {};
    const char* text = reinterpret_cast<const char*>(bytes.data() + (address - base));
    return std::string_view(text, strnlen(text, bytes.size() - (address - base)));
  }
};

// The font as picture.pft lays it out; `fixed`: its fields as addresses, `extra`: one more cell outside the page.
Memory MakeFont(uint32_t base, bool fixed, bool extra) {
  Memory m;
  m.base = base;
  const uint32_t block = sonic06::kPftBinaBase;
  const uint32_t count = sizeof(kCells) / sizeof(kCells[0]) + (extra ? 1 : 0);
  const uint32_t table = 0x10, names = table + count * sonic06::kPftCellBytes;
  std::string text = "text/fontpicture.dds";
  text.push_back('\0');
  std::vector<uint32_t> name_offsets;
  for (const Expected& c : kCells) {
    name_offsets.push_back(uint32_t(text.size()));
    text += c.name;
    text.push_back('\0');
  }
  name_offsets.push_back(uint32_t(text.size()));
  text += "button_far";
  text.push_back('\0');
  m.bytes.assign(block + names + text.size() + 16, 0);
  std::memcpy(m.bytes.data() + block + names, text.data(), text.size());
  const auto field = [&](uint32_t offset) { return fixed ? base + block + offset : offset; };
  m.Put32(block, sonic06::kPftMagic);
  m.Put32(block + 4, field(names));
  m.Put32(block + 8, count);
  m.Put32(block + 12, field(table));
  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t cell = block + table + i * sonic06::kPftCellBytes;
    m.Put32(cell, field(names + name_offsets[i]));
    if (i < sizeof(kCells) / sizeof(kCells[0])) {
      m.Put16(cell + 4, kCells[i].x), m.Put16(cell + 6, kCells[i].y);
      m.Put16(cell + 8, kCells[i].w), m.Put16(cell + 10, kCells[i].h);
    } else {
      m.Put16(cell + 4, 240), m.Put16(cell + 6, 100), m.Put16(cell + 8, 28), m.Put16(cell + 10, 28);
    }
  }
  return m;
}

bool Read(const Memory& m, std::vector<sonic06::PictureCell>& cells) {
  return sonic06::ReadPictureCells(
      m.base, 256, 128, [&](uint32_t a, uint32_t& v) { return m.U32(a, v); },
      [&](uint32_t a, uint16_t& v) { return m.U16(a, v); }, [&](uint32_t a) { return m.Name(a); }, cells);
}

void TestForm(bool fixed) {
  const Memory m = MakeFont(0x40A00000, fixed, true);
  std::vector<sonic06::PictureCell> cells;
  Check(Read(m, cells), fixed ? "fixed-up font read" : "disc font read");
  Check(cells.size() == 10, "ten cells, the one outside the page left out");
  for (size_t i = 0; i < cells.size() && i < 10; ++i) {
    const Expected& e = kCells[i];
    Check(cells[i].name == e.name, "cell name");
    Check(cells[i].x == e.x && cells[i].y == e.y && cells[i].width == e.w && cells[i].height == e.h, "cell rectangle");
    Check(sonic06::PictureControl(cells[i].name).has_value(), "every cell is a button");
  }
}

void TestControls() {
  using any360::sys::XboxControl;
  Check(sonic06::PictureControl("button_a") == XboxControl::kA, "button_a is A");
  Check(sonic06::PictureControl("button_b") == XboxControl::kB, "button_b is B");
  Check(sonic06::PictureControl("button_lt") == XboxControl::kLt, "button_lt is LT");
  Check(sonic06::PictureControl("button_back") == XboxControl::kBack, "button_back is Back");
  Check(!sonic06::PictureControl("button_far").has_value(), "an unknown picture is no control");
}

void TestNotAFont() {
  Memory m = MakeFont(0x40A00000, false, false);
  m.Put32(sonic06::kPftBinaBase, 0x42494E41);
  std::vector<sonic06::PictureCell> cells;
  Check(!Read(m, cells) && cells.empty(), "no FNTP block: nothing read");
  Memory cut = MakeFont(0x40A00000, false, false);
  cut.bytes.resize(sonic06::kPftBinaBase + 0x20);
  Check(!Read(cut, cells), "a table past the readable memory: nothing read");
}

}  // namespace

int main() {
  TestForm(false);
  TestForm(true);
  TestControls();
  TestNotAFont();
  if (g_failures) {
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
  }
  std::printf("picture font: all checks passed\n");
  return 0;
}
