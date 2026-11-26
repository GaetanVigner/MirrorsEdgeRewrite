# 2026-11-26: Mirror's Edge on Any360 against ReXGlue (route2 replay)

Build: MirrorsEdgeRewrite on Any360 `65dcfdb` (origin/main), ReXGlue v0.10.0 runtime of the same executable.
Machine: AMD Ryzen 7 7800X3D (game on cores 0-7), NVIDIA GeForce RTX 5070 Ti (driver 610.88), 32 GB, Windows 11.

## Variants

- **any360**: the defaults (`any360::sys`, all eight groups; `any360::gfx`, Vulkan, 720p, no host MSAA).
- **rexglue**: `--any360_gpu=false --any360_sys_groups=input,xam,files`: ReXGlue's GPU and kernel (threads, objects,
  memory, audio). `input` carries the route's replay; `xam` and `files` are kept on Any360 because the route continues
  the owner's save, which ReXGlue's XAM does not find (with `input` or `input,files` only, every launch stopped at the
  main menu: no level package opened).
- Both with `--any360_gpu_profile=<file>`, which gives ReXGlue's GPU the frame report Any360 gives its own (frame times
  from VdSwap to VdSwap: median, 10% / 1% lows, private memory; Any360 81b3a4b).
- Every launch: `--any360_input_replay=F:\Mirrorsedge\routes\route2.a360input --any360_input_record_from=0`,
  minimized, killed at 112 s (`me_run.ps1`, `me_batch.ps1`). Alternating, 6 launches a variant (`runs-all.txt`).

Launch 365 (any360, with three frame screenshots) fell behind the route (lower draw counts) and is left out; the 1440p
MSAA 4x launch 377 is an image check, not part of the A/B. Kept: 5 any360, 6 rexglue (`runs.txt`). ReXGlue's launches
were checked on route by their memory curve (level load ~+30 s, as in the launches with the file log).

## Results, periods 40-100 s after launch (`bench_window.py`, `result-window-40-100s.txt`)

| | Any360 | ReXGlue | rank test (z) |
|---|---:|---:|---:|
| Average FPS | 30.0 | 30.0 | +0.2 |
| Median frame time | 33.3 ms | 33.3 ms | -0.8 |
| 10% low | 29.3 FPS | 28.9 FPS | +7.3 |
| 1% low | 28.7 FPS | 27.5 FPS | +7.7 |
| Slowest frame (per launch) | 35-36 ms | 38-138 ms | -7.5 |
| Private memory, mean (max) | 4,152 MB (4,213) | 3,828 MB (4,721) | +3.0 |

- Both run at the game's own 30 FPS pacing: the averages are equal by construction; the lows, the slowest frames and
  the memory are the result.
- Every Any360 launch has a higher 1% low (28.7-28.8) than every ReXGlue launch (26.8-27.8).
- ReXGlue's private memory keeps growing through the level (2.97 GB at 40 s to 4.72 GB at 100 s, ~4.7 GB at the kill);
  Any360's stays flat at 4.1-4.2 GB after the load.
- Cross-check with Any360's `tools/frame_lows.py --after 40` (`result-frame_lows-after-40s.txt`): same picture
  (1% low 28.8 against 27.7, z -7.95; 10% low 29.3 against 29.0, z -7.34).
