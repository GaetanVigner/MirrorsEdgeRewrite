# 2026-11-26: Mirror's Edge on Any360 against ReXGlue, uncapped (route2 replay)

Build: MirrorsEdgeRewrite on Any360 `65dcfdb` (origin/main), ReXGlue v0.10.0 runtime of the same executable.
Machine: AMD Ryzen 7 7800X3D (game on cores 0-7), NVIDIA GeForce RTX 5070 Ti (driver 610.88; ReXGlue's log names the
same DXGI adapter), 32 GB, Windows 11. 720p, no host MSAA. Other sessions built on cores 8-15 meanwhile.

## Variants

Every cap lifted the same way on both:
- the game's own limit: `--mirrorsedge_frame_rate=0` (src/frame_rate.cpp: Unreal Engine 3's frame smoothing,
  MaxSmoothedFrameRate 62, returned by the engine's max tick rate getter sub_8254F5E0, answered 0 = no limit; the
  game's Coalesced.ini cannot be edited instead: the game checks it and any edit stops it at boot);
- the vblank the title waits on and the present vsync: `--any360_gpu_vblank_hz=1000` (Any360) / `--vsync=false`
  (ReXGlue).

- **any360**: the defaults otherwise (`any360::sys`, all eight groups; `any360::gfx`, Vulkan).
- **rexglue**: `--any360_gpu=false --any360_sys_groups=input,xam,files`: ReXGlue's GPU and kernel (threads, objects,
  memory, audio). `input` carries the replay; `xam` and `files` stay on Any360 because the route continues the
  owner's save, which ReXGlue's XAM does not find (with `input` or `input,files` only, every launch stopped at the
  main menu).
- Frame times: Any360's report (periods with the diagnostics off) and the runtime GPU's report (VdSwap to VdSwap, Any360
  81b3a4b; since this date it runs without `--any360_gpu_profile`, whose thread sampler would run in every period).
- Every launch: `--any360_input_replay=F:\Mirrorsedge\routes\route2.a360input --any360_input_record_from=0`,
  minimized, killed at 112 s (`me_run.ps1`, `me_batch.ps1`, `me_locked.ps1`). Alternating, 6 a variant
  (`runs-all.txt`).
- Uncapped, the game stays on route: Any360's draw counts a period match the 62 FPS launches' (5,7xx, 3,0xx, 2,5xx,
  1,29x ...), 0 failed draws, the picture right (`shots/uncapped-85s.png`, the cutscene on the roof). Launch 400
  fell off the route (other draw counts) and is left out: 5 Any360 launches, 6 ReXGlue (`runs.txt`). ReXGlue's are
  checked by their memory curve only (no draw counts on its GPU).

## Results, periods 40-100 s after launch (`bench_window.py`, `result-window-40-100s.txt`)

Median of the launches' means (range):

| | Any360 | ReXGlue | rank test on launches (z) |
|---|---:|---:|---:|
| Average FPS | 179 (177-209) | 205 (194-258) | 1.6 |
| Median frame time | 5.65 ms (4.84-5.76) | 4.98 ms (3.92-5.25) | 1.6 |
| 10% low | 144 FPS (141-170) | 170 FPS (161-223) | 1.6 |
| 1% low | 121 FPS (117-128) | 146 FPS (138-173) | 2.7 |
| Slowest frame of the window | 55 ms (24-66) | 23 ms (21-26) | 2.7 |
| Private memory, peak | **4.1 GB** (4.09-4.10) | 13.3 GB (12.3-13.6) | 2.7 |

- ReXGlue is faster uncapped: every ReXGlue launch has a higher 1% low than every Any360 launch (+21% at the
  median), and fewer long frames (Any360: 50-66 ms frames in three launches of five). The average and the 10% low
  lean the same way but are not proven (z 1.6).
- Any360's report names the bottleneck in every period: "the command processor's thread bound".
- Any360 holds 4.1 GB flat; ReXGlue's private memory grows with the frames drawn (5.5 GB at 40 s, 13.3 GB at 100 s
  uncapped; 4.5 GB at 30 FPS, 7.5 GB at 62 FPS over the same route).
- Cross-check, `tools/frame_lows.py --after 40` (`result-frame_lows-after-40s.txt`): steady 1% low 119 against 152
  (median), z 4.8 over periods.

## Parity notes (capped, not the benchmark)

- `capped-62fps/`: vblank and vsync lifted, the game's own 62 FPS limit kept, 2 + 2 launches: both at 61.8 FPS,
  1% low 49 against 52 (not different), private memory 4.1 GB against up to 6.7 GB (7.5 GB at 112 s).
- `capped-30fps/`: the defaults (the game at 30 FPS on a 60 Hz vblank), 6 + 6 launches: both at 30 FPS; lows not
  different (one Any360 launch with half a minute of stutter); 4.0-4.2 GB against 4.5 GB.
- `sampled-run/`: the first 30 FPS run, with ReXGlue's thread sampler running in every counted period: not quoted.
