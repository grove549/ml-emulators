# GB6D � Canon EOS 6D Game Boy / Game Boy Color

这是� Canon EOS 6D（ML 6D.116）的 GB/GBC 模块，核心使� [Walnut-CGB](https://github.com/Mr-PauI/Walnut-CGB)（MIT，单头文件�DMG/GBC、�能优先）�

## libretro 架构

�模块已经改成 libretro 风格� host / core 分层�

```text
gb6d.c        host：菜单�ROM、BMP 3×、ASIF�6D 按键
retro_gb.c      core 适配层：实现 retro_* ABI
gb_core.c       Walnut-CGB 后�
walnut/         Walnut-CGB + minigb APU
```

host �调用标准接口�

```c
retro_set_environment(...);
retro_set_video_refresh(...);
retro_set_audio_sample_batch(...);
retro_set_input_poll(...);
retro_set_input_state(...);
retro_init();
retro_load_game(&game);
while (running) retro_run();
retro_unload_game();
retro_deinit();
```

核心通过 `video_refresh` 输出 160×144 RGB332�6D 扩展像素格式，直接�应 BMP 调色板），�过 `audio_sample_batch` 输出 48kHz 立体声，通过 `input_state` 读取 `RETRO_DEVICE_ID_JOYPAD_*`�

后续� NES/SMS 等机种时，只�要替� `retro_*.c` 适配层和对应核心，host 的菜单�显示�音频�按�不用重写�

## 安�

```text
ML/MODULES/gb.mo
ML/GB/*.gb
ML/GB/*.gbc
```

`ML/GB/` �多列� 32 � ROM，按字母序�ROM �要是合法� Game Boy / Game Boy Color 文件；商� ROM 请使用自己合法拥有的���

� `Games � GB � Start GB` �动�

## 6D 操作

| 6D 按键 | GB 动作 |
| --- | --- |
| 方向� / 多功能控制器 | D-pad，支持斜方向 |
| `SET` | A |
| `PLAY` | B�140ms 脉冲� |
| 按住放大�（Magnify� | B（按住，适合�/跳） |
| `INFO` | Select |
| `MENU` | Start |
| `Q` | �� |

说明�

- 6D �发统�� `UNPRESS_UDLR (0x36)`，方向保持到统一松开�
- `MENU` 作为 Start � GB 消费，运行中不能再打� ML 菜单；�出用 `Q`�
- 放大�� GB 运�期间只作为 B，不执� Canon 放大�

## 显示与音�

- 160×144 � GB 画面� **3×** 放大� 480×432，居�显示（x=120, y=24）；
- 调色板使� RGB332�256 色），GBC 颜色为近似�；
- GB APU 输出 48 kHz 单声道，� Canon ASIF-DMA�
- `Games � GB` 菜单�� `Audio` ON/OFF � `Volume` 1�10�6D �� 10）�

## 构建

```sh
cp -r gb6d magiclantern/modules/gb6d
cd magiclantern
make -C modules/gb6d -j4
```

输出�

```text
modules/gb6d/build/gb.mo
```

`GB_6D=1` 会定� `GB_6D`，启� 6D 原�键码�

## 已构建产�

```text
build/gb.mo   102960 bytes
build/gb.dep  578 bytes
build/gb.sym  2295 bytes
```

- 工具链：xPack GNU Arm Embedded GCC 15.2.1
- `gb.mo` SHA-256：`FF10B575F34AD67CD89E031386C860C4EF73A3E3841E87AFE1E5E432FEF3FE51`
- `gb.dep` � 43 ��解析符号，在 6D.116 � `6D_116.sym` �全部找到�0 missing�
- 主机构建已验证：Walnut-CGB 加载 `dmg-acid2.gb`，连� 30 帧帧缓冲非零
- **尚未� 6D 实机运�**：显�/音�/按键�要实机确�

## 复杂特效优化

�新一�日志：平� **58.8fps**，普通场� core � **12.9ms**，�杂特效峰�约 **26ms**�

已做�

- `WALNUT_GB_HIGH_LCD_ACCURACY=0`�
- CGB 64 � RGB332 调色� LUT�
- `gb_draw_frame` 每帧�做一� 3× 行�制�
- 关闭 16-bit �速路径（6D 会黑屏）�

如果复杂特效仍掉帧，模块会自动进入短� LCD 跳帧：CPU/APU 仍按 60fps 运�，�跳过部分 LCD 行绘制，避免整体掉到 40fps。`-Os` 构建实测更慢，已不再提供�

## 性能诊断

打开 `Debug logging` 后，`ML/LOGS/GB6D.LOG` � 300 帧会写一行：

```text
PERF frames=... fps=... core=总�时/峰� display=总�时/峰� audio_under=... audio_over=...
```

- `core` � Walnut-CGB �帧的模拟耗时�
- `display` � 3× 放大和写 BMP 的�时�
- `audio_under` �音�回调取不到样本的�数�
- `audio_over` �音�环形缓冲�覆盖的�数�

Walnut-CGB � minigb_apu 都使� `-O3`；CGB 调色板用 64 � RGB332 LUT 预�算；关� `WALNUT_GB_HIGH_LCD_ACCURACY` 降低复杂特效时的 PPU ��。音频为 48kHz 立体声，混成单声道后写入 ASIF�

> 注意：`WALNUT_GB_16_BIT_OPS` / `WALNUT_GB_16_BIT_OPS_DUALFETCH` � 6D/ARMv5 上会导致黑屏，已回�；不要再� 6D 构建里打��

## 已知限制

- 3× 居中画面，左右有黑边；没有做 4× 裁切模式�
- GBC 颜色� RGB332 近似，不�精确� CGB 色板�
- �接电池存档和即时存档�
- SGB 边�未使用�
- 部分 ROM � Nintendo logo ��改过时会� ROM �描拒绝�

## 许可

模块、Walnut-CGB � minigb_apu 均为 MIT；�可证分�� `LICENSE-Walnut-CGB`、`LICENSE-minigb-apu`�








