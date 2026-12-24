# 2026-12-24: Mirror's Edge, Any360's ready natives on and off (one exe, uncapped route2)

Build: MirrorsEdgeRewrite `bind-ready-natives` (e9b8260, with the strchr bind still in) on Any360 0.1.1204, shared
patched SDK (`F:\Any360\rexglue-sdk\win-amd64`) codegen: the vmaddfp form is fused (one rounding), as the XAudio mix
bind's `kFused` says (`tools/xaudio_bindings.py mirrorsedge`). Machine: Ryzen 7 7800X3D, game on cores 8-11
(`--any360_cpu_affinity=0x0F00`, "mask 0xF00" in every log), RTX 5070 Ti, lot G lock per launch, 720p.

## What is compared
The natives bound in `bind-ready-natives`, switched off at run time on the same executable:
- **before**: `--any360_xdk_skip=` the 18 new ones: D3D blend, D3D render state, D3D state field, D3D texture size,
  pow, XAudio mix, XAudio I3DL2 reverb, strchr, floor, ceil, unsigned 64-bit to double, _wcsicmp, character class,
  strtol, wcschr, wcsstr, asin / acos, exp. Those run as the game's own recompiled code.
- **after**: `--any360_xdk_skip=strchr` (strchr is dropped from the source: no call on route2 in either verify).
Both arms carry a non-empty skip, so both take the same selecting route; each log's "as host routines" line lists
what runs natively. The `MIRRORSEDGE_BIND_D3D` binds (AddRef, Release, LinkShaders) ignore the skip and run in both.

Every launch: `--any360_input_replay=route2.a360input --any360_input_record_from=0 --mirrorsedge_frame_rate=0
--vsync=false --any360_gpu_vblank_hz=1000 --any360_xdk_unchecked=true --any360_gpu_device=NVIDIA`, minimized,
killed at 112 s, alternating before / after, 5 a variant (`me-ready-ab.ps1`, `runs.txt`, `ab.log`).
Every 10 s the five busiest processes went to `procs.txt`; a launch with more than 10 s of processor time outside
the game over 10 s inside the window would have been marked DISTURBED and replaced: none was.

## Correctness first
Before the A/B, one verify launch (`--any360_xdk_verify=true --any360_xdk_unchecked=true`, route2, Radeon lot,
0.1.1204): 45 M calls compared with the game's own code, 0 different, every new native called (XAudio mix 307,897,
D3D blend 5.17 M, floor 3.27 M, _wcsicmp 2.44 M, exp 728,194 ...) except strchr, dropped for that reason.

## Results, periods 40-100 s after launch (`bench_window.py` of 2026-11-26, `result-window-40-100s.txt`)

| | before (natives off) | after (natives on) | rank test on launch means (z) |
|---|---:|---:|---:|
| Average FPS (mean of periods) | 134.9 | 139.1 | +0.73 |
| Launch means, FPS | 116.8, 139.0, 140.2, 139.9, 138.7 | 141.3, 137.9, 136.0, 139.9, 140.4 | |
| Median frame time | 7.6 ms | 7.2 ms | -0.31 |
| 10% low | 119.0 FPS | 124.1 FPS | +0.73 |
| 1% low | 70.8 FPS | 75.2 FPS | +0.52 |
| Slowest frame of a 5-s period (median) | 20.4 ms | 19.7 ms | +0.31 |
| Private memory (mean of periods) | 2919 MB | 2918 MB | -0.21 |

- No measurable difference: every z is under 1. Before's first launch (116.8 FPS) is the low one and was not
  disturbed (at most 6.5 s outside the game per 10 s); without it both arms are near 139.5 FPS.
- The new natives are mostly short library calls (render state setters, math, string compares); on this route they
  cost nothing and verify cleanly, which is what they are kept for.

## Profiles
One extra launch per arm (not counted above), `--any360_profile_seconds=40 --any360_profile_after=40`:
`profile-before.txt`, `profile-after.txt` (`profile-runs.txt`). After: 2.78 cores busy, 62 s of 111 s under title
functions; top own time 8278B508 (4.1%), 82805728, 8272E2F0, 82A01840, 822B7AA8, 82703910, 829E37C0, 823734B0,
then 82826620 (XAudio I3DL2, bound). The before profile launch crossed the disturbance line once (10.1 s at 70 s).

## Codegen note
A first build of this branch (2026-12-23 16:45) was generated with Crackdown's SDK, whose codegen is unpatched
(vmaddfp as two roundings), while the XAudio mix bind said `kFused`: that verify showed 3,315 differences, all XAudio
mix. Numbers from that build are not used here. ME's `build.ps1` now defaults to the shared patched SDK.
