# Mirror's Edge Rewrite

<!-- benchmark:begin -->
> [!IMPORTANT]
> ## Benchmark: Any360 against ReXGlue, uncapped
>
> Same build, same route (the first level, replayed from a recorded run), every frame cap lifted on both (the game's
> own 62 FPS limit with `--mirrorsedge_frame_rate=0`, the vblank and the vsync), 5 launches on Any360 and 6 on
> ReXGlue, alternating; periods 40-100 s after launch. 2026-11-26, Any360 `65dcfdb`, AMD Ryzen 7 7800X3D,
> NVIDIA GeForce RTX 5070 Ti, 720p. ReXGlue here means its GPU and kernel; the controller, the profile and saves (XAM)
> and the files stay on Any360, which the replayed route needs.
>
> | Median of the launches (range) | Any360 | ReXGlue |
> |---|---:|---:|
> | Average FPS | 179 (177-209) | **205** (194-258) |
> | Median frame time | 5.65 ms | **4.98 ms** |
> | 10% low | 144 FPS | **170 FPS** |
> | 1% low | 121 FPS (117-128) | **146 FPS** (138-173) |
> | Slowest frame | 55 ms (24-66) | **23 ms** (21-26) |
> | Process private memory, peak | **4.1 GB** | 13.3 GB |
>
> ReXGlue is faster today: every ReXGlue launch has a higher 1% low than every Any360 launch (rank test z 2.7), and
> fewer long frames; the average leans the same way (not proven, z 1.6). Any360's own report names its limit: the
> command processor's thread. Any360 holds 4.1 GB where ReXGlue's memory grows with every frame drawn (13.3 GB after
> 100 s uncapped). At the game's usual caps (30 and 62 FPS) both hold the cap with lows that do not differ.
> Method, raw logs and scripts: [docs/perf/2026-11-26-any360-vs-rexglue](docs/perf/2026-11-26-any360-vs-rexglue/NOTES.md).
<!-- benchmark:end -->

**Mirror's Edge (Xbox 360, 2008), statically recompiled to native PC code and rewritten, step by step, onto [Any360](https://github.com/GaetanVigner/Any360).** It starts from a recompilation of the game's executable with ReXGlue v0.10.0, built directly on Any360 from its first day: the sixth title the toolkit runs, and the first on Unreal Engine 3, whose depth pre-pass, predicated tiling and shadow maps fixed renderer bugs every title shares.

**No game data and no game binaries are here.** You need your own copy of the game (the USA disc, title 45410850); the recompiled C++ is generated on your machine from your disc's `default.xex`.

## Where the rewrite stands

<!-- progress:begin -->
[![Mirror's Edge: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 275 of 275 on `any360::sys` |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 283 of 323 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 1 of 53,832 functions rewritten in C++ (0.00%) |

Updated 2026-11-26. Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## What this is

The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` fully translated (the functions reached only through pointers are declared in [config/](config/)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel): the 272 system calls the title imports are all native |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU); the first level is playable through `any360::gfx`: its depth pre-pass, predicated tiling, shadow maps and HDR lighting drawn right |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | not started: the C runtime and XDK functions Any360 already has for the other titles are to be found in this executable and checked in game before they are bound |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

## Any360

[Any360](https://github.com/GaetanVigner/Any360) is the toolkit this rewrite is built on: a system layer, a renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next, and each piece is checked in the games before it is trusted.

- **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
- **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
- **`any360::xdk`**: the functions games link from the XDK (the C runtime's `memcpy`, `memmove`, `memset`, the vector copy), each with a reference model, unit tests and a benchmark, and compared with the game's own code on every call in game before it is bound.

The games rewritten on it, each with the same report of where it stands:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite) (this repository)

How it is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

## Running it on Any360

Both bindings are on by default:

```
mirrorsedge.exe
```

`--any360_gpu=false` draws the game through ReXGlue's GPU instead of `any360::gfx`; `--any360_sys_groups=none` puts the Xbox system calls back on ReXGlue's kernel. `--any360_gpu_occlusion_counts=true` counts the occlusion queries on the GPU (off for now: small models flicker with it). `--mirrorsedge_frame_rate=0` lifts the game's own 62 FPS limit (Unreal Engine 3's frame smoothing; `N` caps it at N, the default keeps the game's), for benchmarks with `--any360_gpu_vblank_hz=1000` (or `--vsync=false` on ReXGlue's GPU).

The pad prompts follow the controller in your hands: each button glyph of the game's prompt font (`UI_Fonts_XboxButtons`) is redrawn, sharp, from Any360's glyph sets for the pad you use (Xbox 360 and One, PlayStation 3 to 5, Switch, Steam Controller and Deck; the keyboard's keys once a bindings file names them, the Any360Launcher's controls page) and for your bindings ([src/glyph_adapter.cpp](src/glyph_adapter.cpp); the sets are copied into `glyphs\` next to the executable by the build, and a release ships that folder too).

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

## Building

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), or make `game\` a junction to it, so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `out\build\mirrorsedge.exe`.
4. Run `out\build\mirrorsedge.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

Code reached only through vtables or data pointers is invisible to the codegen: [tools/find-missing-functions.py](tools/find-missing-functions.py) scans the decrypted image (`out\image\default_image.bin`) for such targets and writes them to [config/discovered-functions.toml](config/discovered-functions.toml); the ones only a run of the game reveals are in [config/overrides.toml](config/overrides.toml).

## Credits

- Mirror's Edge by DICE, published by Electronic Arts (2008).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Electronic Arts or DICE. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.
