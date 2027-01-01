# Stage 1 findings: repository examination

Base: Project-Sunshine-Native/cinnamon-runner @ 04dd5cb (2026-12-31), AGPL-3.0.

## What exists for Wii U
- The upstream README lists Wii U as supported, but the backend lives in a separate repository (`src/wiiu` on a `UNDERTALE-3DS` branch of Project-Sunshine-Native/cinnamon). It is not in this tree and was not found public.
- `src/platformdefs.h`, `src/runner.h` (`OS_WIIU`) and `src/vm_builtins.c` (`os_wiiu`) only define the OS identifier. No Wii U code is compiled.
- No `wiiu` preset exists in `CMakePresets.json`, and no Wii U build workflow exists in `.github/workflows/`.

## Closest existing target: Wii (`src/wii`)
- Uses devkitPro libogc (GX renderer, `wiiuse`, `fat.h`, Tremor/libvorbisidec for audio), so it is PowerPC but not Wii U code.
- Renderer (`wii_renderer.c`) uses GX, which is not available on Wii U. Wii U needs GX2 (via wut/devkitPPC), so the renderer, input, filesystem and audio backends all need replacing.
- Wii build produces `boot.dol` with Homebrew Channel metadata, not an RPX.
- Reusable as reference: the platform-independent core (`data_win.c`, `vm.c`, `runner.c`, native scripts, `lz11`).

## GameMaker version support
- `src/data_win.c` parses GEN8 with version gating up to GMS 2024.14.x (`DataWin_isVersionAtLeast` checks for 2023.x, 2024.6, 2024.13, 2024.14).
- Native scripts exist for UNDERTALE and DELTARUNE Chapters 1–5 (`src/nativeScripts/`).
- The Blazer1009 legacy fork supports only bytecode 16, which is why it could not load Chapter 1 (bytecode 17). Upstream is the better base.

## Changes needed for a Wii U-only preprocessor
- Add a `wiiu` platform target to `CMakeLists.txt` and presets, with a new `src/wiiu` backend (renderer on GX2, input via VPAD/WPAD, filesystem under the Aroma app directory, audio).
- Preprocessor: the Wii U path needs the WUHB packaging step (`wuhbtool`/WUHB Packager) rather than `.dol` output. Not yet examined; WUHB-Packager is the next repo to read.

## Blockers carried over
- devkitPro (wut/devkitPPC) is not installable in the current sandbox, so no RPX can be built here.
- No Wii U hardware for Stage 7 testing.

## Next (Stage 2 prerequisites)
1. Read Nightkingale/WUHB-Packager to confirm the WUHB container format.
2. Decide whether the Wii U backend is written fresh against wut/GX2 or ported from the Wii backend.
3. Get a devkitPro/wut build environment reachable from the sandbox, or build in CI.

## WUHB-Packager (Nightkingale, MIT) — read
- `source/main.py` is a Tkinter GUI that shells out to devkitPro's `wuhbtool`. It does not build the WUHB container itself.
- Command shape: `wuhbtool <app.rpx> <out.wuhb> [--content=DIR] [--name=] [--short-name=] [--author=] [--icon=] [--tv-image=] [--drc-image=]`.
- Image sizes: icon 128x128, TV splash 1280x720, GamePad splash 854x480 (other sizes are resized).
- `wuhbtool` is located via `$DEVKITPRO/tools/bin/wuhbtool` on Linux, or the devkitPro installer registry key on Windows.
- Consequence: valid `.wuhb` output requires devkitPro's `wuhbtool`, so it cannot be produced in this sandbox. Writing a replacement packer from memory would not be a validated WUHB, so it is not attempted.

## Stage 2 attempt status
- devkitPro apt (apt.devkitpro.org) and Docker Hub are blocked by the sandbox proxy, so wut/devkitPPC cannot be installed here.
- Patcher page: `site/index.html` (static, no backend). It selects the game folder, checks for a top-level data.win with a GameMaker `FORM` header, and shows the output name. The preprocess button reports that packaging is unavailable and creates no file.
