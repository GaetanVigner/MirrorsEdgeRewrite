# Mirror's Edge: roadmap

Generated on 2026-11-28 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

All 275 imports run on `any360::sys` (all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel): the 272 system calls the title imports are all native).

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU); the first level is playable through `any360::gfx`: its depth pre-pass, predicated tiling, shadow maps and HDR lighting drawn right.

- Occlusion queries are answered with a fixed count (`--any360_gpu_occlusion_counts=false`, every object visible, as ReXGlue does): with real counts the game's culling makes small models (air conditioners, vents) flicker; the cause is not found yet.
- Frame rate: the game's 30 FPS is not reached everywhere yet.

GPU features `any360::gfx` does not handle yet (40 of 323; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| command processor | MEM_WRITE_CNTR, COND_EXEC, EVENT_WRITE_CFL, DRAW_INDX_2_BIN, SET_STATE, SET_BIN_BASE_OFFSET, IM_STORE |
| primitive types | kTriangleWithWFlags, kExplicitMajorModeForceStart, k2DCopyRectListV1, k2DCopyRectListV2, k2DCopyRectListV3, k2DFillRectList, k2DLineStrip, k2DTriStrip |
| render features | tessellation |
| texture formats | k_1_REVERSE, k_1, k_8_B, k_16_16_EDRAM, k_8_8_8_8_A, k_16_16_16_16_EDRAM, k_32, k_32_32, k_32_32_32_32, k_32_AS_8, k_32_AS_8_8, k_16_MPEG, k_16_16_MPEG, k_8_INTERLACED, k_32_AS_8_INTERLACED, k_32_AS_8_8_INTERLACED, k_16_INTERLACED, k_16_MPEG_INTERLACED, k_16_16_MPEG_INTERLACED, k_32_32_32_FLOAT, k_DXT3A_AS_1_1_1_1, k_8_8_8_8_GAMMA_EDRAM, k_2_10_10_10_FLOAT_EDRAM |
| vertex formats | kUndefined |

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 4,134 | 501,612 | 0 | 0 | 4,134 |
| XDK D3D runtime | 538 | 34,277 | 5 | 0 | 533 |
| C runtime (CRT) | 389 | 21,853 | 14 | 0 | 375 |
| XDK Xbox Live and voice (XOnline, XHV) | 333 | 20,808 | 0 | 0 | 333 |
| XDK audio (XAudio, XMA) | 331 | 19,221 | 0 | 0 | 331 |
| XAPI (Win32 layer over the kernel and XAM) | 195 | 8,410 | 0 | 0 | 195 |
| libpng 1.0.5 and zlib 1.1.4 | 84 | 6,713 | 0 | 0 | 84 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| PhysX (NVIDIA physics) | 4,831 | 462,575 |

## 5. Game code as portable C++

42,997 of 42,997 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 829xxxxx | 8,454 | 228,343 | 0 | 0 |
| code 828xxxxx | 5,234 | 206,296 | 0 | 0 |
| code 82Exxxxx | 4,670 | 96,743 | 0 | 0 |
| code 823xxxxx | 4,236 | 259,859 | 0 | 0 |
| code 826xxxxx | 4,122 | 259,913 | 0 | 0 |
| code 825xxxxx | 3,842 | 259,962 | 0 | 0 |
| code 822xxxxx | 3,816 | 210,738 | 0 | 0 |
| code 824xxxxx | 3,452 | 260,875 | 0 | 0 |
| code 827xxxxx | 3,185 | 257,976 | 0 | 0 |
| code 82Axxxxx | 1,545 | 106,729 | 0 | 0 |
| code 82Bxxxxx | 299 | 21,802 | 0 | 0 |
| code 82Dxxxxx | 142 | 31,471 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).

## 6. This title

- Find why real occlusion counts make the game's culling flicker, then count them on the GPU again.
- Play past the first level on the default binding: saves, sound, the gamepad.
- Find the XDK and C runtime functions Any360 already has in this executable and bind them after a check in game.
