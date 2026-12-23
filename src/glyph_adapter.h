// Sonic the Hedgehog's pad prompts on Any360's glyph sets (glyph_adapter.cpp): the picture fonts the title loads are
// recorded as it loads them, and a thread hands their cells to Any360's glyph pages. Started once the graphics are
// bound, stopped before the runtime shuts down.
#pragma once

namespace sonic06 {

void StartGlyphAdapter();
void StopGlyphAdapter();

}  // namespace sonic06
