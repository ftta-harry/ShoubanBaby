# 守伴 Baby 首次上电验证

## 目标

先验证电源、I²C、OLED、SHT31、WS2812 和看门狗。摄像头和音频在这一步保持关闭，避免把未知的 FFC/GPIO 定义带入调试。

## 操作顺序

1. 安装 PlatformIO，并使用 `firmware/platformio.ini` 打开工程。
2. 根据 ESP32-S3-CAM 实物确认 USB-C 是 5V/VBUS 入口，确认 GND、3V3、GPIO8、GPIO9、GPIO18 没有被摄像头板占用。
3. 只连接 OLED、SHT31 和 WS2812，先不要连接功放和扬声器。
4. 编译并烧录。

```bash
cd firmware
pio run
pio run -t upload
pio device monitor
```

5. 设备启动后连接 `Shouban-Baby`，密码是 `change-me-now`。
6. 打开 `http://192.168.4.1/`，确认温度、湿度和运行时间持续刷新。
   同时检查 `/api/status` 中的 `network_mode`、`ip_address` 和 `sensor_error_count`。
7. 检查 OLED 上的温湿度值，WS2812 应显示绿色状态灯。
8. 断开 SHT31 后重新上电，网页中的 `sht31_ok` 应为 `false`，ESP32 不应反复重启。
   重新接回 SHT31 后，等待一个传感器周期，`sht31_ok` 应自动恢复为 `true`。
9. 暂时阻塞主循环测试看门狗，确认约 8 秒后自动复位。测试完成后删除阻塞代码。

## 通过标准

- USB 供电后没有明显发热
- OLED 稳定显示
- SHT31 读数每 2 秒更新
- WS2812 不闪烁、不乱色
- 网页状态接口返回 JSON
- `/api/health` 在 OLED、SHT31、网络、看门狗均正常且已有一次有效采样时返回 HTTP 200
- 传感器异常不会导致持续重启

## 通过后再做

- 根据实际 FFC 排线定义启用 OV2640 摄像头
- 确认 I²S BCLK、WS、SD、DIN 后启用麦克风和功放
- 增加婴儿哭声检测和移动侦测
- 增加本地录像、事件日志和手机端页面
