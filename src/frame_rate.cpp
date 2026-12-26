// The game's frame rate limit. Unreal Engine 3 caps the frame rate with its frame smoothing: the engine's
// MaxSmoothedFrameRate (62 in the game's Coalesced.ini, at offset 1152 of the engine object, with
// MinSmoothedFrameRate 22 next to it), returned by the engine's max tick rate getter (sub_8254F5E0: 0 when a flag
// of the engine's globals is clear, else MaxSmoothedFrameRate), and the frame loop waits to hold it. The ini is
// checked when the game loads it (any edit stops the game at boot), so the limit is set here, in the title's code,
// the same way under ReXGlue and Any360.
//
// --mirrorsedge_frame_rate: -1 (the default) keeps the game's own limit; 0 lifts it (a max tick rate of 0 is "no
// limit" to the engine): for benchmarks, the game then ticks by its measured delta time; N > 0 caps it at N.
#include <algorithm>
#include <cstring>
#include <unordered_map>

#include <rex/cvar.h>

#include "any360/host/rexglue.h"

REXCVAR_DEFINE_INT32(mirrorsedge_frame_rate, -1, "Mirror's Edge",
                     "Frame rate limit: -1 the game's own (62, frame smoothing), 0 none (benchmarks), N frames a "
                     "second");

namespace {
uint32_t Load(const uint8_t* base, uint32_t at) {
  uint32_t v;
  std::memcpy(&v, base + at, 4);
  return __builtin_bswap32(v);
}
}  // namespace

extern "C" void __imp__sub_8254F5E0(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_8254F5E0(PPCContext& __restrict ctx, uint8_t* base) {
  const int limit = REXCVAR_GET(mirrorsedge_frame_rate);
  if (limit < 0) {
    __imp__sub_8254F5E0(ctx, base);
    return;
  }
  ctx.f1.f64 = double(float(limit));
}

// The push after a landing. Landing sets the pawn's speed back to its speed before the jump less 65
// (TdMove_Landing.SubtractLandingSpeed), then TdPawn.bForceMaxAccelOneFrame gives it full acceleration (6144) for one
// call of the pawn's velocity update (sub_828D0518: the pawn in r3, the time step in f1), which clears the flag. At 60
// FPS that call's step is 8.5 to 9 ms (+50 speed); at 120 FPS it is what is left of the landing's frame, 1 to 8.3 ms
// (+7 to +48), and jumps in a row lose their pace. Above the game's own limit a push cut short is finished in the
// following updates: the flag set for the time missing, the rest of the step as the game has it. A
// push is finished on the ground only: what is left of it is dropped when she leaves it.
extern "C" void __imp__sub_828D0518(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_828D0518(PPCContext& __restrict ctx, uint8_t* base) {
  constexpr uint32_t kFlags = 1052, kForceMaxAccel = 0x40000;  // TdPawn, bForceMaxAccelOneFrame
  constexpr uint32_t kPhysics = 0x68, kWalking = 1;            // Actor.Physics, PHYS_Walking
  constexpr double kPushSeconds = 1.0 / 120, kLeast = 0.0001;
  const int limit = REXCVAR_GET(mirrorsedge_frame_rate);
  if (limit < 0 || (limit > 0 && limit <= 62)) {
    __imp__sub_828D0518(ctx, base);
    return;
  }
  static thread_local std::unordered_map<uint32_t, double> missing;  // pawn -> the push time still owed
  const uint32_t pawn = ctx.r3.u32;
  const double step = ctx.f1.f64;
  const bool walking = base[pawn + kPhysics] == kWalking;
  if (Load(base, pawn + kFlags) & kForceMaxAccel) {  // a landing's own push
    missing.erase(pawn);
    if (walking && kPushSeconds - step > kLeast) missing[pawn] = kPushSeconds - step;
    __imp__sub_828D0518(ctx, base);
    return;
  }
  const auto owed = missing.find(pawn);
  if (owed == missing.end() || !walking) {
    if (owed != missing.end()) missing.erase(owed);
    __imp__sub_828D0518(ctx, base);
    return;
  }
  const double push = std::min(owed->second, step);
  if ((owed->second -= push) <= kLeast) missing.erase(owed);
  const uint32_t flags = __builtin_bswap32(Load(base, pawn + kFlags) | kForceMaxAccel);
  std::memcpy(base + pawn + kFlags, &flags, 4);
  if (step - push <= kLeast) {
    __imp__sub_828D0518(ctx, base);
    return;
  }
  // The push replaces Actor.Acceleration, which the rest of the step reads: put back between the two.
  const PPCContext call = ctx;
  uint8_t acceleration[12];
  std::memcpy(acceleration, base + pawn + 0x10C, sizeof acceleration);
  ctx.f1.f64 = double(float(push));
  __imp__sub_828D0518(ctx, base);
  // The arguments again, but not fpscr: it mirrors the host's MXCSR, which the call may have changed, and an older copy
  // would make the next flush mode switch skip its write.
  const auto fpscr = ctx.fpscr;
  ctx = call;
  ctx.fpscr = fpscr;
  std::memcpy(base + pawn + 0x10C, acceleration, sizeof acceleration);
  ctx.f1.f64 = double(float(step - push));
  __imp__sub_828D0518(ctx, base);
}
