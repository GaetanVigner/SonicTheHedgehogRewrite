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

## What is here

| Piece | State |
|---|---|
| Recompiled | `default.xex` fully translated (the branch targets the analyzer misses are declared in [config/overrides.toml](config/overrides.toml), the functions reached only through pointers in [config/discovered-functions.toml](config/discovered-functions.toml), written by [tools/find-missing-functions.py](tools/find-missing-functions.py)); the C runtime's `setjmp` / `longjmp` (Lua's error handling) named in the manifest |
| System calls | `any360::sys`, every group by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics | `any360::gfx` by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Library functions | the C runtime natives Any360 has, bound at build time (`any360_bind_xdk_crt`); no fibers in this title |
| Game code | not started |

## Credits

- [ReXGlue](https://github.com/rexglue/rexglue-sdk): the recompiler and its runtime.
- [Any360](https://github.com/GaetanVigner/Any360): the native system calls, renderer and host.
- Sonic the Hedgehog is © SEGA. This project is not affiliated with or endorsed by SEGA.

## License

AGPL-3.0: see [LICENSE](LICENSE). The game itself is not covered and is not included.
