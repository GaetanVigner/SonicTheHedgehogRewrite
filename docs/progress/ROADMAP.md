# Sonic the Hedgehog (2006): roadmap

Generated on 2026-12-25 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

145 of 156 imports run on `any360::sys`; 11 do not yet.

| Group | Calls to switch | Opt-in | Ready in Any360 | In Any360, not bound | Missing in Any360 |
|---|---|---|---|---|---|
| video | 11 | 0 | 0 | 11 | 0 |

<details><summary>video: 11 calls</summary>

`VdEnableDisableClockGating` (unbound) `VdGetCurrentDisplayGamma` (unbound) `VdGetCurrentDisplayInformation` (unbound) `VdIsHSIOTrainingSucceeded` (unbound) `VdPersistDisplay` (unbound) `VdQueryVideoFlags` (unbound) `VdQueryVideoMode` (unbound) `VdRetrainEDRAM` (unbound) `VdRetrainEDRAMWorker` (unbound) `VdSetDisplayMode` (unbound) `XGetVideoMode` (unbound)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (1 of 286; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|
| texture formats | k_1_REVERSE |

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
| XDK D3DX and XGraphics (shader compiler) | 4,179 | 477,244 | 2 | 0 | 4,177 |
| XDK audio (XAudio, XMA) | 474 | 36,513 | 10 | 0 | 464 |
| C runtime (CRT) | 513 | 33,359 | 16 | 0 | 497 |
| XDK D3D runtime | 626 | 33,350 | 42 | 0 | 584 |
| XAPI (Win32 layer over the kernel and XAM) | 134 | 6,728 | 3 | 0 | 131 |
| zlib 1.2.3 | 8 | 2,690 | 0 | 0 | 8 |
| library functions among the game code | 13 | 563 | 1 | 0 | 12 |
| XDK Xbox Live and voice (XOnline, XHV) | 11 | 325 | 0 | 0 | 11 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| Havok Physics (3.x) | 2,147 | 158,423 |
| Kynapse (AI) (version not established) | 1,679 | 106,383 |
| CRI Audio 2.02.11, criHeap 0.84.01 and CRI Base 1.00.04 (CRIWARE) | 541 | 22,065 |
| Lua 5.0 | 375 | 17,799 |

## 5. Game code as portable C++

26,155 of 26,155 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 824xxxxx | 4,658 | 264,042 | 0 | 0 |
| code 822xxxxx | 4,093 | 256,902 | 0 | 0 |
| code 823xxxxx | 3,826 | 259,320 | 0 | 0 |
| code 821xxxxx | 3,366 | 161,474 | 0 | 0 |
| code 825xxxxx | 3,261 | 161,722 | 0 | 0 |
| code 826xxxxx | 2,559 | 124,188 | 0 | 0 |
| code 828xxxxx | 2,164 | 141,869 | 0 | 0 |
| code 827xxxxx | 1,169 | 200,465 | 0 | 0 |
| code 82Axxxxx | 1,015 | 39,176 | 0 | 0 |
| code 829xxxxx | 22 | 639 | 0 | 0 |
| code 82Bxxxxx | 22 | 10,668 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).
