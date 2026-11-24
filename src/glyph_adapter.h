// Mirror's Edge's pad prompts on Any360's glyph sets (glyph_adapter.cpp): a thread that finds the button font and hands
// its cells to Any360's glyph pages. Started once the graphics are bound, stopped before the runtime shuts down.
#pragma once

namespace mirrorsedge {

void StartGlyphAdapter();
void StopGlyphAdapter();

}  // namespace mirrorsedge
