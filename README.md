<!-- title_readme:icon begin ff3fe25e -->
<img src="docs/icon.png" alt="Mirror's Edge icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin dbe1f0be -->
# Mirror's Edge (Xbox 360) — native PC recompilation (static recomp) on Any360

**Mirror's Edge on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts from a recompilation of the game's executable with ReXGlue v0.10.0, built directly on Any360 from its first day: the sixth title the toolkit runs, and the first on Unreal Engine 3, whose depth pre-pass, predicated tiling and shadow maps fixed renderer bugs every title shares.

<!-- title_readme:header end -->
<!-- title_readme:badges begin a15c4cbd -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/MirrorsEdgeRewrite?label=release)](https://github.com/GaetanVigner/MirrorsEdgeRewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.865-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin cd93cf50 -->
## Screenshots

<p align="center">
<img src="docs/screenshots/pope-office-720p.jpg" width="24%" alt="Mirror's Edge Xbox 360 recompiled PC screenshot – Robert Pope's office at 720p, Any360 0.1.824"/>
<img src="docs/screenshots/handshake-720p.jpg" width="24%" alt="Mirror's Edge Xbox 360 recompiled PC screenshot – first person in Pope's office at 720p, Any360 0.1.824"/>
<img src="docs/screenshots/office-cutscene-720p.jpg" width="24%" alt="Mirror's Edge Xbox 360 recompiled PC screenshot – the office cutscene at 720p, Any360 0.1.824"/>
<img src="docs/screenshots/main-menu-720p.jpg" width="24%" alt="Mirror's Edge Xbox 360 recompiled PC screenshot – the main menu at 720p, Any360 0.1.811"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin c85c58dc -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/MirrorsEdgeRewrite/releases/latest](https://github.com/GaetanVigner/MirrorsEdgeRewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (the USA disc, title 45410850); the recompiled C++ is generated on your machine from your disc's `default.xex`.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin 3e036e5b -->
## Benchmark

Frame rate uncapped, the same route every launch (route2, a recorded input replay from boot through the menus into the first level; the game's 62 FPS limit, the vblank and the vsync lifted); Ryzen 7 7800X3D (game on cores 0-7), RTX 5070 Ti, 32 GB, Windows 11. Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 none (2026-11-26) | Any360 pre-0.1.568 (2026-11-26) |
|---|---:|---:|
| Average FPS | 205.0 | **179.0** |
| Median FPS | 200.8 | **177.0** |
| 10% low FPS | 170.0 | **144.0** |
| 1% low FPS | 146.0 | **121.0** |
| Private memory | 13.3 GB | **4.1 GB** |
| Render resolution | 1280x720 (1x) | **1280x720 (1x)** |
| Launches | 6 | **5** |
| Raw runs | [logs](docs/perf/2026-11-26-any360-vs-rexglue/NOTES.md) | [logs](docs/perf/2026-11-26-any360-vs-rexglue/NOTES.md) |

- Any360 none: ReXGlue only: the same build on ReXGlue's own GPU and kernel (not Any360), for comparison; memory grows with every frame drawn. Periods 40-100 s after launch (older protocol, not cut to gameplay by a log marker); medians of the launches.
- Any360 pre-0.1.568: Periods 40-100 s after launch (older protocol, not cut to gameplay by a log marker); medians of the launches. No new column for the 2026-12-14 release: release benches come later as a separate pass.

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![Mirror's Edge: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 261 of 275 on `any360::sys`, 11 more in Any360 but not bound yet (ReXGlue answers them), 3 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 42,828 functions rewritten in C++ (0%) |

Updated 2026-12-25, built and tested with Any360 0.1.1224 (42005da4). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

<!-- title_readme:stages begin c6b7756a -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` fully translated (the functions reached only through pointers are declared in [config/](config/)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU); the first level is playable through `any360::gfx`: its depth pre-pass, predicated tiling, shadow maps and HDR lighting drawn right |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | bound on Any360 0.1.1204: the C runtime (memset, the copies, string compares, math through the generated binds), the D3D render state, blend, state field and texture size setters, the HiZ setters, and the XAudio mix and I3DL2 reverb; checked in game against the game's own code (45 M calls, 0 different, route2) and measured on and off on one executable with no measurable difference on route2 (5+5 launches, none disturbed, launch-means rank test z within ±0.73; [2026-12-24 A/B](docs/perf/2026-12-24-ready-natives/NOTES.md)) |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->

## What still runs on ReXGlue

Checked offline on 2026-12-25 against Any360 0.1.1452. 11 of the 275 imports still go to ReXGlue's runtime. Each has an implementation in `any360::sys` (`layer/sys/ppc/exports.cpp`), but neither `system_exports.inc` nor `ANY360_REXGLUE_GRAPHICS_EXPORTS` binds it. They are the display-mode and EDRAM video calls: `VdEnableDisableClockGating`, `VdGetCurrentDisplayGamma`, `VdGetCurrentDisplayInformation`, `VdIsHSIOTrainingSucceeded`, `VdPersistDisplay`, `VdQueryVideoFlags`, `VdQueryVideoMode`, `VdRetrainEDRAM`, `VdRetrainEDRAMWorker`, `VdSetDisplayMode`, `XGetVideoMode`. They move once Any360's opt-in binding for them lands. No import is missing from Any360, and none of the remaining ones is online-only: the network and Xbox Live calls the game imports are bound, and Any360 stubs them. The runtime's own base also stays on ReXGlue: the recompiled code's context and memory, its startup, logging and options.

<!-- title_readme:built-on begin ef2db7e3 -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite) (this repository)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
<!-- title_readme:running begin 91baa7e0 -->
## Running it

Both bindings are on by default:

```
mirrorsedge.exe
```

`--any360_gpu=false` draws the game through ReXGlue's GPU instead of `any360::gfx`; `--any360_sys_groups=none` puts the Xbox system calls back on ReXGlue's kernel. `--any360_gpu_occlusion_counts=true` counts the occlusion queries on the GPU (off for now: small models flicker with it).

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin 52e74113 -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), or make `game\` a junction to it, so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `out\build\mirrorsedge.exe`.
4. Run `out\build\mirrorsedge.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

Code reached only through vtables or data pointers is invisible to the codegen: [tools/find-missing-functions.py](tools/find-missing-functions.py) scans the decrypted image (`out\image\default_image.bin`) for such targets and writes them to [config/discovered-functions.toml](config/discovered-functions.toml); the ones only a run of the game reveals are in [config/overrides.toml](config/overrides.toml).

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin 20935d36 -->
## Credits

- Mirror's Edge by DICE, published by Electronic Arts (2008).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin a11e10da -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by Electronic Arts or DICE. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->