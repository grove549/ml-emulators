# ML Emulators — GB/GBC & NES for Canon EOS

Magic Lantern emulator modules for Canon EOS cameras.

| Module | Core | Systems |
| --- | --- | --- |
| `gb.mo` | Walnut-CGB | Game Boy / Game Boy Color |
| `nes.mo` | QuickNES | NES / Famicom |

This release is the **multi-model HAL** build. The emulator cores are shared;
camera keys, volume limits, display class and audio class are selected at runtime
from a 34-model table.

> **Only Canon EOS 6D / 6D.116 has runtime verification.** Other models are
> compile + symbol checked only. See the compatibility table below.

## Download

Release: **v2026.12.02**

Direct `.mo` downloads:

| Variant | GB | NES |
| --- | --- | --- |
| FULL | [`gb_full.mo`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/gb_full.mo) | [`nes_full.mo`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/nes_full.mo) |
| NO_AUDIO | [`gb_noaudio.mo`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/gb_noaudio.mo) | [`nes_noaudio.mo`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/nes_noaudio.mo) |
| NO_AUDIO + NO_PALETTE | [`gb_noaudio_nopal.mo`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/gb_noaudio_nopal.mo) | [`nes_noaudio_nopal.mo`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/nes_noaudio_nopal.mo) |

## Compatibility

### FULL — 13 models

Audio and custom palette symbols are available.

```text
100D 1100D 500D 550D 5D2 5D3 600D
60D 650D 6D 700D 70D EOSM
```

Only `6D.116` is runtime verified.

### NO_AUDIO — 12 models

These models do not export the ASIF DAC playback symbols. The module loads
without audio; video, input and save RAM still work.

```text
200D 50D 6D2 750D 7D2 80D 850D
M50 R R5 SX70 SX740
```

### NO_AUDIO + NO_PALETTE — 4 models

These additionally do not export `LCD_Palette`. The camera's default palette
is used, so colors may be wrong.

```text
5D4 77D M6II RP
```

### NO_SYM — 5 models

No matching upstream `.sym` was available, so static adaptation was not done.

```text
5DSR 7D R6 XF605
```

`7D_MASTER` is not a target model.

## Install

1. Pick the variant for your camera.
2. Rename it to the short module filename:

   ```text
   gb_full.mo          -> ML/modules/gb.mo
   nes_full.mo         -> ML/modules/nes.mo
   gb_noaudio.mo       -> ML/modules/gb.mo
   nes_noaudio.mo      -> ML/modules/nes.mo
   gb_noaudio_nopal.mo -> ML/modules/gb.mo
   nes_noaudio_nopal.mo-> ML/modules/nes.mo
   ```

3. Remove any other `gb*.mo` / `nes*.mo` from `ML/modules/` to avoid duplicate
   menu entries.
4. Remove `ML/modules/LOADING.LCK` if it exists.
5. Put ROMs in:

   ```text
   ML/GB/*.gb
   ML/GB/*.gbc
   ML/NES/*.nes
   ```

6. Boot with Magic Lantern:

   ```text
   Games -> GB
   Games -> NES
   ```

ROMs are not included. Use legally obtained ROM files.

## 6D controls

| Function | Camera | QEMU keyboard |
| --- | --- | --- |
| D-pad | Arrow pad | Arrow keys |
| A | SET | `Space` |
| B short | PLAY | `P` |
| B hold | Zoom In | `Z` |
| B release | Zoom release | `X` |
| Start | MENU | `M` |
| Select | INFO | `I` |
| Exit | Q | `Q` |

`SET` is A. `PLAY` is a B pulse; hold Zoom In for B hold. `MENU` is Start in
game, not the ML menu. Exit with `Q`.

NES input handles the 6D-specific `0x54 -> 0x05` SET sequence. Short press and
hold are both supported.

## Verified

Canon EOS 6D / 6D.116, QEMU:

```text
GB halt_bug        Passed
GB instr_timing    Passed
GB cpu_instrs      Passed all tests
GB save            loaded / written
NES MMC3           Passed
NES save           loaded / written
Q exit / shutdown  OK
```

Symbol checks against the 30 upstream `.sym` files:

```text
SYMBOLS_OK 29
NO_SYM      5
```

No other model has runtime verification.

## Build

These are ML modules. Build inside a Magic Lantern source tree, with the module
directory under `modules/` and the usual ARM toolchain.

```sh
# FULL
make

# NO_AUDIO
make GB6D_NO_AUDIO=1        # GB
make NES6D_NO_AUDIO=1       # NES

# NO_AUDIO + NO_PALETTE
make GB6D_NO_AUDIO=1 GB6D_NO_PALETTE=1
make NES6D_NO_AUDIO=1 NES6D_NO_PALETTE=1
```

Outputs are `build/gb.mo` and `build/nes.mo`.

The variant binaries in this repository were built against ML for 6D.116 and
checked with the upstream release `.sym` files.

## Known limitations

- Only 6D is runtime tested.
- NO_AUDIO variants have no sound.
- NO_AUDIO + NO_PALETTE variants use the camera default palette; colors may be
  wrong.
- NES A is written directly to the core with a release fail-safe; very long A
  holds are intentionally bounded.
- DMG OAM bug is not implemented in the Walnut core; `oam_bug` test fails.
- Real-camera ASIF audio quality and LCD tearing still need recording-based
  verification.

## Repository layout

```text
gb/                  GB module source, Walnut core, build files
nes/                 NES module source, QuickNES, build files
variants/            six built .mo variants and manifest
ADAPTATION.md        per-model symbol/variant table
```

## License

See `LICENSE`, `gb/LICENSE-Walnut-CGB`, `gb/LICENSE-minigb-apu`,
`nes/LICENSE-QuickNES`, and the upstream Magic Lantern / QuickNES / Walnut
licenses.
