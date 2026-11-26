// The game's frame rate limit. Unreal Engine 3 caps the frame rate with its frame smoothing: the engine's
// MaxSmoothedFrameRate (62 in the game's Coalesced.ini, at offset 1152 of the engine object, with
// MinSmoothedFrameRate 22 next to it), returned by the engine's max tick rate getter (sub_8254F5E0: 0 when a flag
// of the engine's globals is clear, else MaxSmoothedFrameRate), and the frame loop waits to hold it. The ini is
// checked when the game loads it (any edit stops the game at boot), so the limit is set here, in the title's code,
// the same way under ReXGlue and Any360.
//
// --mirrorsedge_frame_rate: -1 (the default) keeps the game's own limit; 0 lifts it (a max tick rate of 0 is "no
// limit" to the engine): for benchmarks, the game then ticks by its measured delta time; N > 0 caps it at N.
#include <rex/cvar.h>

#include "any360/host/rexglue.h"

REXCVAR_DEFINE_INT32(mirrorsedge_frame_rate, -1, "Mirror's Edge",
                     "Frame rate limit: -1 the game's own (62, frame smoothing), 0 none (benchmarks), N frames a "
                     "second");

extern "C" void __imp__sub_8254F5E0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8254F5E0(PPCContext& __restrict ctx, uint8_t* base) {
  const int limit = REXCVAR_GET(mirrorsedge_frame_rate);
  if (limit < 0) {
    __imp__sub_8254F5E0(ctx, base);
    return;
  }
  ctx.f1.f64 = double(float(limit));
}
