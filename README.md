# Mirror's Edge Rewrite

Mirror's Edge (Xbox 360, 2008), statically recompiled to native PC code with [ReXGlue](https://github.com/rexglue/rexglue-sdk)
and run on [Any360](https://github.com/GaetanVigner/Any360): every system call on `any360::sys`, the GPU on
`any360::gfx` (Vulkan) by default.

**This repository holds no game data and no game code.** You need your own copy of the game (USA disc); the
recompiled C++ is generated on your machine from your disc's `default.xex`.

## Status

| | |
|---|---|
| Recompilation | `default.xex` translated (ReXGlue v0.10.0); 1 branch target and 2 functions found at run time in [config/overrides.toml](config/overrides.toml), 170 from [tools/find-missing-functions.py](tools/find-missing-functions.py) |
| System calls | the 272 the title imports are all native in `any360::sys` |
| Runtime GPU (`--any360_gpu=false`) | boots and runs at its 30 FPS |
| Any360 GPU (default) | renders wrong (the HDR 7e3 target's resolve clear is not done yet) and runs at about 5 FPS: being fixed in Any360 |

## Building (Windows)

Visual Studio 2022 with the C++ and Clang tools, the ReXGlue SDK v0.10.0 install (`-Sdk`), an Any360 checkout
(`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (or make `game\` a junction to it), so that `game\default.xex` exists.
2. `powershell -File codegen.ps1` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1` builds `out\build\mirrorsedge.exe`.
4. Run it; `--any360_gpu=false` keeps the runtime's GPU, `--any360_sys_groups=none` the runtime's system calls.
