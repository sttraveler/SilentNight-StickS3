# Silent Night · 发条八音盒

![Silent Night](cover.png)

Standalone music box for **M5Stack StickS3**. The deer, Christmas tree and brass key are drawn in real time. The device synthesizes the melody locally. No Wi-Fi, account or SD card is needed to run it.

## Download · 下载

**[Silent Night v1.0.1 · StickS3 BIN](https://github.com/sttraveler/SilentNight-StickS3/raw/refs/tags/v1.0.1/firmware/SilentNight-StickS3-v1.0.1-0x0000.bin)**

The default speaker volume is now **200/255**, up from 120/255 in v1.0.0. The melody, animation and controls are unchanged.

独立八音盒的默认音量从 120 调至 **200/255**。曲目、画面和操作保持不变。

Flash this merged BIN at `0x0000` on M5Stack StickS3. It replaces the installed firmware and can overwrite saved settings.

此文件是独立八音盒的完整固件，烧录地址为 `0x0000`。烧录会替换板上程序，可能覆盖原有设置。

SHA-256  `2f1d054ca8d6cd2668d0d4d3e416ec0c9fbeaa0460207e31cfa7cd0d56df2bbf`

## 玩法 / Controls

- 短按正面 A 键一次，上弦一圈，增加 18 秒。连按三次可听完一遍《平安夜》。
- 播放时轻摇机身，触发金色星尘。剩余 8 秒开始减速，最后 4 秒音量逐渐降低。补拧即可继续。
- Press A to wind the key. Each turn adds 18 seconds. Press three times for a full rendition of Silent Night.
- Shake gently while playing for golden stardust. The music slows and fades as the spring runs down. Press A again to keep playing.

## Build

Open `SilentNight/SilentNight.ino` in Arduino IDE with the src directory alongside it. Select M5StickS3 under M5Stack. The build uses Arduino IDE 1.8.19, M5Stack 3.3.10-a, M5Unified 0.3.1 and M5GFX 0.3.1. Board settings include 8 MB flash, OPI PSRAM, QIO, default_8MB partitions, USB CDC enabled.

The release BIN combines the ESP32-S3 bootloader, partition table, OTA boot data and application.

## Credits

Pixel drawing utilities adapted from [nongxl/flame_StickS3](https://github.com/nongxl/flame_StickS3). Copyright (c) 2026 nongxl. MIT license retained in LICENSE.
Melody adapted from Silent Night by Franz Xaver Gruber. This project synthesizes its own sound and uses no external recording.

