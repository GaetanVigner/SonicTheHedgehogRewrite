<img src="docs/icon.png" alt="Sonic the Hedgehog icon" width="128" height="128" align="right"/>

# Sonic the Hedgehog (Xbox 360, 2006) — native PC recompilation (static recomp) on Any360

**Status: Alpha** — boots through the menus into the game on Any360 (Sonic's episode, Soleanna town: HUD, dialogue and pause menu work, 0 failed draws, ~50 FPS); action stages and the rest of the story not checked yet.

**Sonic the Hedgehog (2006) on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. It starts from a recompilation of the game's `default.xex` with ReXGlue v0.10.0, built directly on Any360 from its first day.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 534507D6); the recompiled C++ is generated on your machine from your disc's `default.xex`.

## Build

1. Dump your own disc into `game\` (a folder or a junction to it), so that `game\default.xex`, `game\xenon\` and `game\win32\` exist. `tools\xiso_extract.py` lists and extracts files from an Xbox 360 disc image.
2. Get the ReXGlue SDK (v0.10.0) and an [Any360](https://github.com/GaetanVigner/Any360) checkout.
3. Generate the recompiled code, then build (Visual Studio 2022 with its Clang component):

   ```powershell
   .\codegen.ps1 -Sdk <ReXGlue SDK>
   .\build.ps1 -Sdk <ReXGlue SDK> -Any360 <Any360 checkout>
   ```

4. Run `out\build\sonic06.exe` (it finds `game\` next to itself or in the repository), or pass `--game_data_root=<folder>`.

## Progress

<!-- progress:begin -->
[![Sonic the Hedgehog (2006): rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 145 of 156 on `any360::sys`, 11 more in Any360 but not bound yet (ReXGlue answers them) |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 1 of 26,168 functions rewritten in C++ (0.00%) |

Updated 2026-12-25, built and tested with Any360 0.1.1391 (20f18942). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## Tested

| Date | Any360 | Reached |
|---|---|---|
| 2026-12-22 | 0.1.983 (7cbdb7ca) | Logos, title screen, main menu, Single Player, Episode Select, Sonic, the opening CG movie (Start skips it), then Soleanna town: HUD, dialogue box, pause menu. 1,435 draws a frame, 0 failed, 46-53 FPS (RTX 5070 Ti). |
| 2026-12-22 | 0.1.1007 (50e8e927) | Rebuilt for x86-64-v3; same route on the Radeon (4 cores): Sonic runs around the town under a stick replay (camera, hint rings, NPC tips), 0 failed draws, no warning or error. |
| 2026-12-23 | 0.1.1145 (9b3bf7b0) | The XDK library natives bound (`src/xdk_natives.cpp`) and the pad-prompt glyph adapter: same route to the town, 58 M calls checked against the game's own code (`--any360_xdk_verify`), 0 different; the adapter hands the 10 button pictures to Any360's glyph pages at boot. |
| 2026-12-24 | 0.1.1324 (47111a0d) | Rebuilt with the D3D layout written at build time and memcpy bound: D3D self-test (Radeon) 0 different on AddRef, Release, texture level bytes (300 of 3,000 declined), set shader constants, dirty constants, dirty words, buffer append and CreateTexture (Reserve and GpuBeginShaderConstantF4: every call declined, not proven); intro movie under a 60 s verify (NVIDIA), 10 M calls compared, 0 different. |
| 2026-12-25 | 0.1.1391 (20f18942) | D3D self-test (Radeon): all 11 cases 0 different, none declined but 300 of 3,000 texture level bytes; Reserve, GpuBeginShaderConstantF4 and DrawVerticesUP now pass. Route to Tails in the town under a 300 s verify (Radeon), 174 M calls compared, 0 different (Reserve and GpuBeginShaderConstantF4 13.6 M and 12.6 M of them). The main menu's button prompts follow the player's glyph family (PS4 forced: cross and circle). |

Not checked yet: the prompts redrawn on screen (no picture prompt on the route yet; a pad's set needs a visible run); XAudio's I3DL2 reverb and its process (bound, not reached on the route); action stages (Wave Ocean on), bosses, the Shadow and Silver episodes, the last story; audio; loading a save; Linux (the build files carry the other ports' Linux path, codegen skipped when the disc is absent; nothing built or run there).

Unattended runs: `--any360_input_script="28:start,32:a,35:a,...,86:a,98:start,101:a,104:start,107:a"` (a every 3 s from 32 to 86) reaches the town at ~110-120 s from a fresh profile.

## What is here

| Piece | State |
|---|---|
| Recompiled | `default.xex` fully translated (the branch targets the analyzer misses are declared in [config/overrides.toml](config/overrides.toml), the functions reached only through pointers in [config/discovered-functions.toml](config/discovered-functions.toml), written by [tools/find-missing-functions.py](tools/find-missing-functions.py)); the C runtime's `setjmp` / `longjmp` (Lua's error handling) named in the manifest |
| System calls | `any360::sys`, every group by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics | `any360::gfx` by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Library functions | the C runtime natives Any360 has, bound at build time (`any360_bind_xdk_crt`, `any360_bind_d3d_textures`); the other XDK natives Any360 recognises here (CRT, XAPI, XAudio, libpng, zlib and D3D state on this title's device layout, `src/d3d_layout.h`) in [src/xdk_natives.cpp](src/xdk_natives.cpp); no fibers in this title |
| Input and prompts | the controllers through `any360::sys` (the bindings file and its mapper); the button pictures of `picture.pft` redrawn with Any360's glyph sets ([src/glyph_adapter.cpp](src/glyph_adapter.cpp), its reader tested by `tests/picture_font_tests.cpp`) |
| Game code | not started |

### What still runs on ReXGlue

- The runtime's base: the recompiled code's context and memory, startup, the window, logging and settings.
- 11 of the game's 156 imports, all video calls that `any360::sys` has but no Any360 binding include binds yet, so ReXGlue's runtime answers them: `VdEnableDisableClockGating`, `VdGetCurrentDisplayGamma`, `VdGetCurrentDisplayInformation`, `VdIsHSIOTrainingSucceeded`, `VdPersistDisplay`, `VdQueryVideoFlags`, `VdQueryVideoMode`, `VdRetrainEDRAM`, `VdRetrainEDRAMWorker`, `VdSetDisplayMode`, `XGetVideoMode`. Any360's opt-in binding for them is in progress. No import is missing from Any360, and none is online-only.

## Credits

- [ReXGlue](https://github.com/rexglue/rexglue-sdk): the recompiler and its runtime.
- [Any360](https://github.com/GaetanVigner/Any360): the native system calls, renderer and host.
- Sonic the Hedgehog is © SEGA. This project is not affiliated with or endorsed by SEGA.

## License

AGPL-3.0: see [LICENSE](LICENSE). The game itself is not covered and is not included.
