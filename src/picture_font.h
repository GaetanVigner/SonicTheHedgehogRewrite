// The cells of a Sonicteam::TextFontPicture's picture font (a .pft: BINA, FNTP block at +0x20), read from the title's
// memory through the reader the caller gives. glyph_adapter.cpp reads guest memory with it; tests/picture_font_tests.cpp
// reads byte buffers.
#pragma once

#include <cstdint>
#include <optional>
#include <string_view>
#include <vector>

#include "any360/sys/input_glyphs.h"

namespace sonic06 {

inline constexpr uint32_t kPftBinaBase = 0x20, kPftCellBytes = 12;
inline constexpr uint32_t kPftMagic = 0x464E5450;  // "FNTP"

struct PictureCell {
  std::string_view name;
  uint32_t x = 0, y = 0, width = 0, height = 0;
};

// The controller control a picture shows, or none for a picture that is not a button.
inline std::optional<any360::sys::XboxControl> PictureControl(std::string_view name) {
  using any360::sys::XboxControl;
  struct Entry {
    std::string_view name;
    XboxControl control;
  };
  static constexpr Entry kEntries[] = {
      {"button_a", XboxControl::kA},       {"button_b", XboxControl::kB},       {"button_x", XboxControl::kX},
      {"button_y", XboxControl::kY},       {"button_lb", XboxControl::kLb},     {"button_rb", XboxControl::kRb},
      {"button_lt", XboxControl::kLt},     {"button_rt", XboxControl::kRt},     {"button_start", XboxControl::kStart},
      {"button_back", XboxControl::kBack},
  };
  for (const Entry& e : kEntries) {
    if (e.name == name) return e.control;
  }
  return std::nullopt;
}

// Reads the cells of the .pft at `data`. `u32(address, out)` and `u16(address, out)` read big-endian words and return
// false where nothing can be read; `name(address)` gives the NUL-terminated text there (empty where unreadable). A
// field of the block is an offset from the block (as on the disc) or, below the image, an address the title's reader
// fixed up. Cells outside a page of `page_width` x `page_height` are left out. False when `data` holds no FNTP block.
template <class U32, class U16, class Name>
bool ReadPictureCells(uint32_t data, uint32_t page_width, uint32_t page_height, U32 u32, U16 u16, Name name,
                      std::vector<PictureCell>& cells) {
  cells.clear();
  const uint32_t block = data + kPftBinaBase;
  uint32_t magic = 0, count = 0, table_field = 0;
  if (!u32(block, magic) || magic != kPftMagic || !u32(block + 8, count) || !u32(block + 12, table_field)) return false;
  if (count > 256) return false;
  const auto resolve = [block](uint32_t field) { return field < 0x10000 ? block + field : field; };
  const uint32_t table = resolve(table_field);
  for (uint32_t i = 0; i < count; ++i) {
    const uint32_t cell = table + i * kPftCellBytes;
    uint32_t name_field = 0;
    uint16_t x = 0, y = 0, w = 0, h = 0;
    if (!u32(cell, name_field) || !u16(cell + 4, x) || !u16(cell + 6, y) || !u16(cell + 8, w) || !u16(cell + 10, h)) {
      return false;
    }
    if (!w || !h || uint32_t(x) + w > page_width || uint32_t(y) + h > page_height) continue;
    cells.push_back({name(resolve(name_field)), x, y, w, h});
  }
  return true;
}

}  // namespace sonic06
