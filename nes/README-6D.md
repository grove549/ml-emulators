# NES6D � Canon EOS 6D / QuickNES

这是 [lauris-nl/nes6d](https://github.com/lauris-nl/nes6d) � 6D 版本，但**核心已替�� [QuickNES](https://github.com/kode54/QuickNES_Core)**（GPL-2.0）�

原来的自� NES 核心��� Mapper 0/1/4，兼容�和 CPU/PPU/APU 行为有限；QuickNES �成熟� NES 模拟器核心，�持绝大�数常� Mapper（NROM、UxROM、CNROM、MMC1、MMC3、MMC5、VRC、FME-7 等），带完整 APU 和成比例音�输出�

��录保� NES6D � ML 外壳（菜单�ROM �描�720×480 显示、ASIF-DMA 音��6D 按键队列），�� `nes_core_*` 后面的核心换掉�

## 6D 操作

| 6D 按键 | NES 动作 |
| --- | --- |
| 方向� / 多功能控制器 | D-pad，支持斜方向 |
| `SET` | A（按�/松开� |
| `PLAY` | B�140ms 脉冲� |
| 按住放大�（Magnify / Zoom In� | B（按住，适合�/连发� |
| `INFO` | Select |
| `MENU` | Start |
| `Q` | �� NES |

说明�

- 6D 没有�立的 B �，所� `PLAY` � B ���脉冲；需要按� B（例如马里奥跑动）时，用放大��
- 6D �发一� `UNPRESS_UDLR (0x36)`，不�四个�立松�事件。方向按下后保持到统�松开，并�� 6D 的八�方向/斜方向码�
- `MENU` 作为 Start � NES 消费，运行中不能再打� ML 菜单；�出用 `Q`�
- `SET` � A �使用 press/release；`INFO`/`MENU`/`PLAY` �脉冲�

## 音量

� `Games � NES` 菜单里：

- `Audio` 必须� `ON`�
- `Volume` �� `1` � `ASIF_MAX_VOL`�6D � 10）；
- `1` �轻，数�越大越响；`Audio = OFF` 为静音�

音量� `Start NES` 时应用到 Canon 音�输出；如果已经进入游戏，先� `Q` �出，改完再重新启动�

## 构建

把本�录�制到魔�源码树：

```sh
cp -r nes6d magiclantern/modules/nes6d
cd magiclantern
make -C modules/nes6d -j4
```

生成�

```text
modules/nes6d/build/nes.mo
```

必须� `NES_6D=1`（会定义 `NES_6D`）�standalone 模块构建通常不会定义 `CONFIG_6D`；若� 6D 平台树中编译，`CONFIG_6D` 也会�动启用�

## 安�

```text
ML/MODULES/nes.mo
ML/NES/*.nes
```

- `ML/NES/` �多列� 32 � `.nes` 文件，按字母序�
- 使用 QuickNES � Mapper �持，覆盖绝大多数常� iNES 游戏；不�持的 Mapper 会明�报错�
- 不包�任何 ROM 或商业游戏数�，�使用自己合法拥有的 ROM�
- 6D 上使� 6D.116 � `autoexec.bin` � `ML/modules/6D_116.sym`；不要使� 6D 的模块�

## 已构建的产物

```text
build/nes.mo   441608 bytes
build/nes.dep  682 bytes
build/nes.sym  24869 bytes
```

- 工具链：xPack GNU Arm Embedded GCC 15.2.1
- `nes.mo` SHA-256：`2B3A4B28F68F38BEF219018BEF2E763E5DA629E465BD5F805512CE8F5B708E0B`
- `nes.dep` � 45 ��解析符号，在 6D.116 � `6D_116.sym` �全部找到�0 missing�
- 已确认编译进 6D 分支：`nes6d: NES menu registered (6D keymap)` 字�串
- QuickNES � Blip_Buffer 均衡器需� `libm`；链接时已把 `libm`/`libgcc` 静�链进模块，不依赖相机�出 `cos/exp/pow`
- **尚未� 6D 实机运�**：核心替�、按�、�号依赖和编译已验证，显�/音�/性能仍需实机��

## 核心替换验证

除了编译，另� Windows 主机测试程序直接驱动同一� QuickNES 核心�

- 加载���制的 NROM 测试 ROM�16 KiB PRG + 8 KiB CHR，非商业游戏）；
- 连续运� 10 帧；
- 输出 `256×240`、`pitch=272`、`palette_begin=0`、`palette_size=64`�
- 每帧音�约 `798�799` � 48 kHz 样本；带 pulse 音的测试 ROM � `5581` �非零样本�
- � 10 帧有 `61440` �非零像素，palette 索引� 0�63 范围内�

这验证了 QuickNES � ROM 读取、CPU/PPU、palette、帧缓冲和音频输出路径；6D 上的 ML 显示/音�/按键仍需实机验证�

## 渲染方式�60fps�

当前构建使用 `NES6D_LEGACY_RENDER=0`�

- `Video`: `Exact 2x`�512×480）或 `Stretch fullscreen`�720×480）；
- `Buffer`: �保留 `Direct`，�终写可� buffer�

注意：Direct 60fps �能仍有撕裂；这是为了 60 帧做的取舍�

## 已知限制

1. � NES6D 的显示�`LCD_Palette`、FIO � ASIF-DMA 音�仍� 6D 编写�6D 符号全部存在，但实际颜色/声音/帧率�测试�
2. QuickNES � Mapper 覆盖比旧核心大得多，但不保证 100%；个�依赖特殊时序/CHR-RAM 的游戏仍�能有�题�
3. � PAL 时序、即时存档�电池存档（QuickNES ���持存档，� NES6D 外壳暂未接）�
4. 6D � `MENU` �映射� Start，无法在游戏�使用 ML 菜单；`Q` �出�
5. 放大�� NES 运�期间只作为 B，不执� Canon 放大；�出后恢��

## 测试清单

- [ ] 四个方向各按/放，�认不粘键�
- [ ] �方向斜按，确认不会卡住两�正交方向�
- [ ] `SET` = A，按住放大键 = B，`PLAY` 脉冲 B�
- [ ] `INFO` = Select，`MENU` = Start�
- [ ] `Q` �出后 ML 菜单/屏幕恢��常�
- [ ] �不同 Mapper � ROM，确认能�动或给出明确的不�持提示；
- [ ] �查声音是否�常、画面是否为 512×480 居中 2×�
- [ ] 打开 Debug logging，查� `ML/LOGS/NES-*.LOG` � `NESRAW.LOG`�

## 许可

上游项目� GPL-2.0 兼�；Doom/NES 商业 ROM 不随�项目分发�






