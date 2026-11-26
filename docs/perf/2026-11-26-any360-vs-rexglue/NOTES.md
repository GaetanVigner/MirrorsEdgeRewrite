# 2026-11-26: Mirror's Edge on Any360 against ReXGlue (route2 replay)

Build: MirrorsEdgeRewrite on Any360 `65dcfdb` (origin/main), ReXGlue v0.10.0 runtime of the same executable.
Machine: AMD Ryzen 7 7800X3D (game on cores 0-7), NVIDIA GeForce RTX 5070 Ti (driver 610.88; ReXGlue's log names the
same DXGI adapter), 32 GB, Windows 11. 720p, no host MSAA.

## Variants

- **any360**: the defaults (`any360::sys`, all eight groups; `any360::gfx`, Vulkan).
- **rexglue**: `--any360_gpu=false --any360_sys_groups=input,xam,files`: ReXGlue's GPU and kernel (threads, objects,
  memory, audio). `input` carries the route's replay; `xam` and `files` stay on Any360 because the route continues
  the owner's save, which ReXGlue's XAM does not find (with `input` or `input,files` only, every launch stopped at the
  main menu: no level package opened).
- Frame times: Any360's report (frame to frame of its presentation of the guest's swaps, periods with the
  diagnostics off only) and, for ReXGlue's GPU, the runtime report of Any360 81b3a4b (VdSwap to VdSwap). Since
  MirrorsEdgeRewrite's commit of this date the runtime report runs without `--any360_gpu_profile`: the thread sampler
  it used to need ran all the time, where Any360's report leaves it out of the periods it counts.
- Every launch: `--any360_input_replay=F:\Mirrorsedge\routes\route2.a360input --any360_input_record_from=0`,
  minimized, killed at 112 s (`me_run.ps1`, `me_batch.ps1`). Alternating, 6 launches a variant (`runs.txt`), all kept:
  every Any360 launch on route by its draw counts, every ReXGlue launch by its memory curve (the level load at ~+30 s,
  as in launches with the file log).

## Results, periods 40-100 s after launch (`bench_window.py`, `result-window-40-100s.txt`)

Medians of the six launches' means (range in brackets):

| | Any360 | ReXGlue |
|---|---:|---:|
| Average FPS | 30.0 (26.1-30.0) | 30.0 (30.0-30.0) |
| Median frame time | 33.3 ms (33.3-36.6) | 33.3 ms (33.3-33.4) |
| 10% low | 29.3 FPS (20.5-29.3) | 28.9 FPS (28.8-29.2) |
| 1% low | 28.8 FPS (18.3-28.8) | 27.8 FPS (27.2-28.0) |
| Slowest frame of a 5-s period, median of all periods | 35.0 ms | 36.5 ms |
| Private memory in the window | 4.0-4.2 GB, flat | 2.9 GB rising to 4.4-4.5 GB (4.0-4.8 GB at 112 s) |

- Rank test on the launch means: 10% and 1% lows z 1.92, private memory z 2.88. The lows are **not** a proven
  difference: five Any360 launches have a higher 1% low (28.5-28.8) than every ReXGlue launch (27.2-28.0), but launch
  389 had stutter from ~60 to ~90 s (frames up to 197 ms, the command processor busy 100-120 ms a frame, no loading),
  which no other launch of either variant shows. Not investigated.
- Both hold the game's own 30 FPS: the averages are equal by construction.
- ReXGlue's private memory keeps growing through the level; Any360's stays flat after loading.
- Cross-check, Any360's `tools/frame_lows.py --after 40` (`result-frame_lows-after-40s.txt`): steady 1% low 27.8 both
  (Any360's mean pulled down by launch 389; median 28.7 against 27.8), 10% low z +6.4 / 1% low z +7.2 over periods
  (periods are nested in launches: the launch test above is the one to quote).

## The first run, with the sampler on ReXGlue's side (`sampled-run/`)

5 Any360 and 6 ReXGlue launches with `--any360_gpu_profile` on both (launch 365, with frame screenshots, fell behind
the route and is left out). Any360 1% low 28.7-28.8 against 26.8-27.8 (launch test z 2.74), but ReXGlue's thread
sampler ran in every period it counted while Any360's report counts only periods without it: kept for the record,
not quoted.
