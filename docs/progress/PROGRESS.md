# Sonic the Hedgehog (2006): progress

Built and tested on Any360 0.1.983 (7cbdb7ca), ReXGlue v0.10.0 codegen, NVIDIA RTX 5070 Ti (Vulkan).

| Step | State |
|---|---|
| Recompiled | `default.xex` fully translated: 37,248 functions registered (4 branch targets in `config/overrides.toml`, 74 pointer-reached functions in `config/discovered-functions.toml`; `tools/find-missing-functions.py --verify`: 0 failures). `vector_alias_check.py`: none. |
| setjmp / longjmp | the C runtime's `setjmp` 0x826E5030 and `longjmp` 0x826E4F10 named in the manifest (8 and 22 call sites; Lua's error handling). |
| Fibers | none (`tools/xapi_fibers.py`). |
| System calls | every group on `any360::sys` (stateless, files, objects, threads, memory, xam, input, audio). |
| Graphics | `any360::gfx` (Vulkan). |
| Library functions | the XDK C runtime natives Any360 has, bound at build time (`any360_bind_xdk_crt`). |
| Game code | nothing rewritten yet. |

## Milestones

| Date | Any360 | Reached |
|---|---|---|
| 2026-12-22 | 0.1.983 (7cbdb7ca) | SEGA / Sonic Team / CRIWARE logos, title screen (Press Start), main menu, Single Player → Episode Select → Sonic, the opening CG movie. No warning or error in the log over 100 s. |
| 2026-12-22 | 0.1.983 (7cbdb7ca) | In game: Start skips the opening movie, Sonic stands in Soleanna's town (HUD, dialogue box, pause menu with Continue / Save / Quit). 1,435 draws a frame, 0 failed, 46-53 FPS. |

## Driving it unattended

The game reads the first controller; `--any360_input_script` plays presses on it (seconds:button from the start). From a
fresh profile, `28:start` then `a` every 3 s from 32 to 86 reaches the opening movie of Sonic's episode at ~95 s; `start` at 98 and 104 skips it, and the town loads by ~110 s.
