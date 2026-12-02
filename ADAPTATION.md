# GB6D / NES6D 机型适配列表

依据：`ChaseChanCN/magiclantern` Releases v2026-10-04 � 30 � `.sym`�
� `dist/packages/<model>/gb.mo`、`nes.mo` 做未定义符号�查�

## 标�

| 标� | �� |
|---|---|
| FULL | 当前音�+Palette 版本符号完整 |
| NO_AUDIO | � ASIF DAC 符号，需要无音�变� |
| NO_AUDIO+NO_PALETTE | 无音频，且缺 `LCD_Palette` |
| NO_SYM | 上游 Release 没有该机� `.sym`，无法静态�配 |
| UNTESTED | �做�号�查，没有该机型实�/QEMU 运�验� |

## 适配�

| 机型 | 固件 | 架构 | 匹配 .sym | 符号状� | 适配结� |
|---|---|---|---|---|---|
| 100D | 101 | armv5te | 100D_101.sym | OK | FULL；未实测 |
| 1100D | 105 | armv5te | t3_105.sym | OK | FULL；未实测 |
| 200D | 101 | armv7-a | 200D_101.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| 500D | 111 | armv5te | 500D_111.sym | OK | FULL；未实测 |
| 50D | 109 | armv5te | 50D_109.sym | � audio_configure、SetNextASIFDACBuffer | NO_AUDIO；未实测 |
| 550D | 109 | armv5te | 550D_109.sym | OK | FULL；未实测 |
| 5D2 | 212 | armv5te | 5D2_212.sym | OK | FULL；未实测 |
| 5D3 | 113/123 | armv5te | 5D3_113/123.sym | OK | FULL；未实测 |
| 5D4 | 133 | armv7-r | 5D4_133.sym | � 7 �，含 LCD_Palette | NO_AUDIO+NO_PALETTE；未实测 |
| 5DSR | 112 | armv7-r | � | NO_SYM | �� 5DSR_112.sym |
| 600D | 102 | armv5te | 600D_102.sym | OK | FULL；未实测 |
| 60D | 111 | armv5te | 60D_111.sym | OK | FULL；未实测 |
| 650D | 104 | armv5te | 650D_104.sym | OK | FULL；未实测 |
| 6D | 116 | armv5te | 6D_116.sym | OK | FULL；QEMU 已验� |
| 6D2 | 111 | armv7-a | 6D2_111.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| 700D | 115 | armv5te | 700D_115.sym | OK | FULL；未实测 |
| 70D | 112 | armv5te | 70D_112.sym | OK | FULL；未实测 |
| 750D | 110 | armv7-r | 750D_110.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| 77D | 110 | armv7-a | 77D_110.sym | � 7 � | NO_AUDIO；未实测 |
| 7D | 203 | armv5te | � | NO_SYM | �� 7D_203.sym |
| 7D2 | 112 | armv7-r | 7D2_112.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| 80D | 103 | armv7-r | 80D_103.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| 850D | 100 | armv7-a | 850D_100.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| EOSM | 202 | armv5te | EOSM_202.sym | OK | FULL；未实测 |
| M50 | 110 | armv7-a | M50_110.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| M6II | 111 | armv7-a | M6II_111.sym | � 7 � | NO_AUDIO；未实测 |
| R | 180 | armv7-a | R_180.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| R5 | 152 | armv7-a | R5_152.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| R6 | 150 | armv7-a | � | NO_SYM | �� R6_150.sym |
| RP | 160 | armv7-a | RP_160.sym | � 7 � | NO_AUDIO；未实测 |
| SX70 | 111 | armv7-a | SX70_111.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| SX740 | 102 | armv7-a | SX740_102.sym | � 6 � ASIF | NO_AUDIO；未实测 |
| XF605 | 101 | armv7-a | � | NO_SYM | �� XF605_101.sym |

�：`7D_MASTER` 不是�标列表中的�式机型；当前只� NO_SYM，不纳入正式适配�

## 汇�

```text
FULL                 13
NO_AUDIO             12
NO_AUDIO+NO_PALETTE   4
NO_SYM                5  �5DSR�7D、R6、XF605，另 7D_MASTER�
```

## 下一步实�

1. `FULL`：现有模块可直接用于符号�查；仍需要各机型实机/QEMU 验证�
2. `NO_AUDIO`：新增编译开关，完全移除 ASIF 符号引用，保留��/输入/存档�
3. `NO_AUDIO+NO_PALETTE`�5D4 额�移� `LCD_Palette` 写入�
4. `NO_SYM`：需要�应机型 `.sym` 或匹配的 ML 构建�

当前�� 6D 模块写入 SD；其他机型仍� `STATIC_ONLY`�


## ���£������ѱ���

�����Ž������ 6 �����壺

```text
gb_full.mo
gb_noaudio.mo
gb_noaudio_nopal.mo
nes_full.mo
nes_noaudio.mo
nes_noaudio_nopal.mo
```

29 ���� `.sym` �Ļ���ȫ��ͨ�����ż�飺

```text
SYMBOLS_OK 29
NO_SYM      5
```

NO_AUDIO+NO_PALETTE ���ͣ�

```text
5D4 77D M6II RP
```

�����ϣ�� `dist/variants/manifest.json`��
