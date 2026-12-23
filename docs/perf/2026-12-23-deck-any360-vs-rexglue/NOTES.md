# 2026-12-23: Mirror's Edge on Any360 against ReXGlue on the Steam Deck, uncapped (route2 replay)

Build: Mirror's Edge Linux build on Any360 0.1.1128 (`~/any360-tests/me/build-1128/mirrorsedge`; before the 0.1.1129-0.1.1140
resolve-extent bug). Steam Deck LCD (AMD Custom GPU 0932, RADV VANGOGH, Mesa driver 0x6801063), kernel
7.2.15-valve1-nofrl, Desktop Mode (no gamescope), 800p, no host MSAA. Run as a `systemd-run --user` unit, 5 launches a
variant, alternating, 133 s each (`run_me_rexglue_ab2.sh` -> `~/any360-tests/run_ab.sh`).

## Variants
Both: `--mirrorsedge_frame_rate=0 --any360_gpu_vblank_hz=1000 --vsync=false`, `--any360_input_replay=route2.a360input
--any360_input_record_from=0`, game data from the Any360 launcher Flatpak, user data reset from the same seed each launch.
- **any360**: defaults (`any360::sys`, `any360::gfx` Vulkan).
- **rexglue**: `--any360_gpu=false --any360_sys_groups=input,xam,files` (ReXGlue's GPU and kernel; input, XAM and files on
  Any360 for the replay and the save). Both variants log "Vulkan device 'AMD Custom GPU 0932 (RADV VANGOGH)'".

## Results, periods 60-130 s after launch (`bench_window.py` of 2026-11-26, `result-window-60-130s.txt`)

| | Any360 | ReXGlue | rank test on launch means (z) |
|---|---:|---:|---:|
| Average FPS (mean of periods) | 63.2 | 48.6 | +2.61 |
| Median frame time | 15.7 ms | 20.2 ms | -2.61 |
| 10% low | 54.5 FPS | 44.7 FPS | +2.61 |
| 1% low | 43.6 FPS | 32.2 FPS | +2.61 |
| Slowest frame of a 5-s period (median) | 23.9 ms | 36.0 ms | -2.61 |

z 2.61 is the largest a 5-against-5 rank test can give: no launch of one variant overlaps the other. Any360: +30% average
FPS, +35% 1% low.

## GPU clock and load, 60-120 s of each launch (`*.usage.txt`: gpu_busy %, sclk MHz, gpu W)

| launch | sclk | busy | W |
|---|---:|---:|---:|
| any360 r1-r5 | 1241, 1250, 1221, 1244, 1243 | 96-100% | 14.3-14.7 |
| rexglue r1-r5 | 1126, 1099, 1135, 1127, 1158 | 98-100% | 14.2-14.8 |

Both variants are GPU-bound at the same power (~14.5 W). Kernel log of the boot: no "dpm has been disabled" (`sclk_check.sh`).

## Replaces the void series of 2026-12-22/23
The first series (Deck folder `me-rexglue-ab`, Any360 12.1 vs ReXGlue 10.8 FPS) ran after a resume during which the
kernel disabled GPU DPM: sclk stayed at 200 MHz under load. It is void and not archived. The Deck was rebooted before this
series. Before any Deck series: `journalctl -k -b | grep "dpm has been disabled"` must be empty, and run 1's sclk must
not sit at 200 MHz.
