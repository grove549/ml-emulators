# ML Emulators — GB/GBC & NES for Canon EOS
# ML Emulators — 佳能 EOS 的 GB/GBC 与 NES 模拟器

Magic Lantern emulator modules for Canon EOS cameras.  
佳能 EOS 相机的 Magic Lantern 模拟器模块。

| Module | Core | Systems |
| --- | --- | --- |
| `gb.mo` | Walnut-CGB | Game Boy / Game Boy Color |
| `nes.mo` | QuickNES | NES / Famicom |

This is the **multi-model HAL** release. The cores are shared; keys, volume,
display class and audio class are selected at runtime from a 34-model table.

这是 **多机型 HAL** 版本。模拟器核心共用；按键、音量、显示类别和音频类别
在运行时从 34 机型表中选取。

> **Only Canon EOS 6D / 6D.116 has runtime verification. Other models are
> compile + symbol checked only.**
>
> **只有 Canon EOS 6D / 6D.116 做过运行验证。其他机型只做了编译和符号检查。**

---

## 中文

### 1. 下载哪个包

Release: **v2026.12.02**

每个 zip 内已经放好短文件名：

```text
gb.mo
nes.mo
INSTALL-zh.txt
INSTALL-en.txt
```

| 变体 | 下载 | 适用机型 |
|---|---|---|
| FULL | [`ml-emulators-full-v2026.12.02.zip`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/ml-emulators-full-v2026.12.02.zip) | 100D 1100D 500D 550D 5D2 5D3 600D 60D 650D 6D 700D 70D EOSM |
| NO_AUDIO | [`ml-emulators-noaudio-v2026.12.02.zip`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/ml-emulators-noaudio-v2026.12.02.zip) | 200D 50D 6D2 750D 7D2 80D 850D M50 R R5 SX70 SX740 |
| NO_AUDIO + NO_PALETTE | [`ml-emulators-noaudio-nopal-v2026.12.02.zip`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/ml-emulators-noaudio-nopal-v2026.12.02.zip) | 5D4 77D M6II RP |

暂不适配：

```text
5DSR 7D R6 XF605
```

这些机型缺上游 `.sym`，无法做静态适配。

### 2. 安装步骤

1. 确认相机型号和固件，按上表选择变体。
2. 下载对应 zip，解压到电脑。
3. 打开相机 SD 卡的：
   ```text
   ML/modules/
   ```
4. 删除里面旧的：
   ```text
   gb*.mo
   nes*.mo
   LOADING.LCK
   ```
   避免重复 Games 菜单或模块跳过加载。
5. 把 zip 内的：
   ```text
   gb.mo
   nes.mo
   ```
   复制到：
   ```text
   ML/modules/gb.mo
   ML/modules/nes.mo
   ```
   **不要改名**，必须保持短名 `gb.mo`、`nes.mo`。
6. ROM 放到：
   ```text
   ML/GB/*.gb
   ML/GB/*.gbc
   ML/NES/*.nes
   ```
   本发布不包含 ROM。
7. 相机启动 Magic Lantern，进入：
   ```text
   Games -> GB
   Games -> NES
   ```
8. 选择 `Start GB` 或 `Start NES`。

### 3. 6D 按键

| 功能 | 相机按键 |
|---|---|
| 方向 | 方向键 |
| A | SET |
| B 短按 | PLAY |
| B 按住 | 放大键按住 |
| B 松开 | 松开放大键 |
| Start | MENU |
| Select | INFO |
| 退出 | Q |

`MENU` 在游戏内是 Start，不是 ML 菜单。退出用 `Q`。

### 4. 常见问题

- **Games 里没有 GB/NES**：检查 `ML/modules/LOADING.LCK` 是否残留；检查模块是否放错大小写/目录。
- **模块加载失败**：选错变体。DIGIC6/7/8 多数需要 NO_AUDIO；5D4/77D/M6II/RP 需要 NO_AUDIO+NO_PALETTE。
- **没有声音**：NO_AUDIO 变体本来就没有音频。
- **颜色不对**：NO_AUDIO+NO_PALETTE 使用相机默认调色板。
- **ERR70**：重启相机；不要使用半按快门映射。

### 5. 已验证

6D.116，QEMU：

```text
GB halt_bug        Passed
GB instr_timing    Passed
GB cpu_instrs      Passed all tests
GB save            loaded / written
NES MMC3           Passed
NES save           loaded / written
Q exit / shutdown  OK
```

符号检查：

```text
29 个有 .sym 的机型全部通过
5 个机型没有 .sym
```

### 6. 编译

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

输出：

```text
build/gb.mo
build/nes.mo
```

### 7. 限制

- 只有 6D 做过运行验证。
- NO_AUDIO 无音频。
- NO_AUDIO+NO_PALETTE 颜色可能不正确。
- DMG OAM bug 未实现。
- 实机音频和撕裂仍需录音/录屏确认。

---

## English

### 1. Which package

Release: **v2026.12.02**

Each zip already contains short module filenames:

```text
gb.mo
nes.mo
INSTALL-zh.txt
INSTALL-en.txt
```

| Variant | Download | Cameras |
|---|---|---|
| FULL | [`ml-emulators-full-v2026.12.02.zip`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/ml-emulators-full-v2026.12.02.zip) | 100D 1100D 500D 550D 5D2 5D3 600D 60D 650D 6D 700D 70D EOSM |
| NO_AUDIO | [`ml-emulators-noaudio-v2026.12.02.zip`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/ml-emulators-noaudio-v2026.12.02.zip) | 200D 50D 6D2 750D 7D2 80D 850D M50 R R5 SX70 SX740 |
| NO_AUDIO + NO_PALETTE | [`ml-emulators-noaudio-nopal-v2026.12.02.zip`](https://github.com/grove549/ml-emulators/releases/download/v2026.12.02/ml-emulators-noaudio-nopal-v2026.12.02.zip) | 5D4 77D M6II RP |

Not adapted yet:

```text
5DSR 7D R6 XF605
```

These lack matching upstream `.sym` files.

### 2. Installation

1. Identify the camera model and firmware; choose the matching variant above.
2. Download and extract the zip.
3. Open the camera SD card:
   ```text
   ML/modules/
   ```
4. Remove old:
   ```text
   gb*.mo
   nes*.mo
   LOADING.LCK
   ```
5. Copy from the zip:
   ```text
   gb.mo
   nes.mo
   ```
   to:
   ```text
   ML/modules/gb.mo
   ML/modules/nes.mo
   ```
   **Do not rename them.** The short names are required.
6. Put ROMs in:
   ```text
   ML/GB/*.gb
   ML/GB/*.gbc
   ML/NES/*.nes
   ```
   No ROMs are included.
7. Boot Magic Lantern:
   ```text
   Games -> GB
   Games -> NES
   ```
8. Select `Start GB` or `Start NES`.

### 3. 6D controls

| Function | Camera |
|---|---|
| Direction | D-pad |
| A | SET |
| B tap | PLAY |
| B hold | hold Zoom In |
| B release | release Zoom In |
| Start | MENU |
| Select | INFO |
| Exit | Q |

`MENU` is Start in-game, not the ML menu. Use `Q` to exit.

### 4. Troubleshooting

- **No GB/NES in Games**: remove `ML/modules/LOADING.LCK`; verify the module directory.
- **Module refuses to load**: wrong variant. Most DIGIC6/7/8 bodies need NO_AUDIO; 5D4/77D/M6II/RP need NO_AUDIO+NO_PALETTE.
- **No sound**: NO_AUDIO has no audio by design.
- **Wrong colors**: NO_AUDIO+NO_PALETTE uses the camera default palette.
- **ERR70**: restart the camera; do not use the half-shutter mapping.

### 5. Verified

6D.116, QEMU:

```text
GB halt_bug        Passed
GB instr_timing    Passed
GB cpu_instrs      Passed all tests
GB save            loaded / written
NES MMC3           Passed
NES save           loaded / written
Q exit / shutdown  OK
```

Symbol checks:

```text
29 models with .sym passed
5 models have no .sym
```

### 6. Build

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

Outputs:

```text
build/gb.mo
build/nes.mo
```

### 7. Limitations

- Only 6D has runtime verification.
- NO_AUDIO has no audio.
- NO_AUDIO+NO_PALETTE may show wrong colors.
- DMG OAM bug is not implemented.
- Real-camera audio and LCD tearing still need recording-based checks.

---

## Repository layout

```text
gb/                  GB module source, Walnut core, build files
nes/                 NES module source, QuickNES, build files
variants/            six raw .mo variants and manifest
ADAPTATION.md        per-model symbol/variant table
```

## License

See `LICENSE`, `gb/LICENSE-Walnut-CGB`, `gb/LICENSE-minigb-apu`,
`nes/LICENSE-QuickNES`, and the upstream Magic Lantern / QuickNES / Walnut
licenses.
