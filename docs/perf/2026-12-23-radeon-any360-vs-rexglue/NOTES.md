# 2026-12-23: Mirror's Edge on Any360 against ReXGlue on the AMD Radeon iGPU, uncapped (route2 replay)

Build: MirrorsEdgeRewrite 4c68704 on Any360 0.1.1126 (b7794adb), shared SDK codegen 0004, ReXGlue v0.10.0 runtime of
the same executable. Machine: Ryzen 7 7800X3D, game on cores 12-15 (`--any360_cpu_affinity=0xF000`, "mask 0xF000" in
every log), AMD Radeon(TM) Graphics (the 2-CU iGPU, device 0x164E), lane B lock (lot R) per launch. 720p, no host MSAA.

## Variants
Every cap lifted the same way on both: `--mirrorsedge_frame_rate=0` and `--vsync=false`.
- **any360**: defaults (`any360::sys`, `any360::gfx` Vulkan), `--any360_gpu_device=Radeon --any360_gpu_vblank_hz=1000`.
  Each log: "Vulkan device AMD Radeon(TM) Graphics".
- **rexglue**: `--any360_gpu=false --any360_sys_groups=input,xam,files --d3d12_adapter=1` (ReXGlue's D3D12 GPU and
  kernel; input, XAM and files stay on Any360 for the replay and the save, as on 2026-11-26). Each log: "DXGI adapter:
  AMD Radeon(TM) Graphics".
- Every launch: `--any360_input_replay=route2.a360input --any360_input_record_from=0`, minimized, killed at 112 s,
  alternating rexglue / any360, 5 a variant (`me-radeon-ab.ps1`, `runs.txt`, `ab.log`).

## Results, periods 40-100 s after launch (`bench_window.py` of 2026-11-26, `result-window-40-100s.txt`)

| | Any360 | ReXGlue | rank test on launch means (z) |
|---|---:|---:|---:|
| Average FPS (mean of periods) | 30.2 | 22.6 | +2.19 |
| Median frame time | 33.2 ms | 45.0 ms | -2.40 |
| 10% low | 26.1 FPS | 20.7 FPS | +2.40 |
| 1% low | 24.1 FPS | 18.0 FPS | +2.61 |
| Slowest frame of a 5-s period (median) | 45.5 ms | 57.7 ms | -1.57 |
| Private memory (max, launch median) | 3.37 GB | 3.65 GB, growing (2.1 to 4.1 GB) | |
| CPU (process, cores; report periods 5-10) | 1.2 | 3.2 | |
| GPU | 100% | 95% | |

- Any360 is faster on this GPU-bound iGPU: +34% average FPS, +34% 1% low, with 38% of ReXGlue's CPU.
- ReXGlue's first launch (29.3 FPS, 2.1 GB) is faster than its next four (20-22 FPS, 3.6-4.1 GB); Any360's five agree
  (28.6-31.6 FPS).
- 0 lost devices on Any360 0.1.1126 (the out-of-range constant read fixed in 0.1.1126).
- Any360 reports a period every 10 s, ReXGlue's runtime GPU every 5 s (6 against 12 periods in the window); the test
  to quote is on the launch means.
