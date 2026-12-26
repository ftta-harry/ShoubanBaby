# 守伴 Baby 固件 v0.2

这是第一版可运行固件骨架，采用 PlatformIO + Arduino。当前版本完成主控初始化、I²C 传感器、OLED 状态页、WS2812 状态灯、SoftAP/网页状态接口和 ESP32 内部任务看门狗，并补充了上电诊断接口和传感器自动重试。

## 编译

```bash
cd firmware
./build.sh
../.pio-venv/bin/pio run -t upload
../.pio-venv/bin/pio device monitor
```

## 默认使用方式

不填写 Wi-Fi 时，设备启动 SoftAP。

- SSID `Shouban-Baby`
- 密码 `change-me-now`
- 浏览器打开 `http://192.168.4.1/`
- 状态接口 `http://192.168.4.1/api/status`
- 健康检查 `http://192.168.4.1/api/health`

`/api/status` 现在包含固件版本、网络模式、设备 IP、循环计数、传感器错误计数和看门狗状态。SHT31 在启动时未连接时，固件会每个传感器周期重试，不需要复位设备。健康检查会在至少完成一次有效温湿度采样后才返回成功。

可以用 POST 请求测试状态灯。颜色值会限制在 0 到 255。

```bash
curl -X POST 'http://192.168.4.1/api/led?r=0&g=30&b=80'
```

## 需要按实物复核

ESP32-S3-CAM 不同商家的 OV2640 FFC 定义和 GPIO 资源可能不同。`config.h` 里的 GPIO 是系统原理图 v1 的建议值，摄像头驱动和 I²S 音频驱动需要拿到实际板卡后再启用。


本机已安装 PlatformIO Core 6.2.0，放在工程目录上一级的 `.pio-venv`，PlatformIO 缓存放在 `firmware/.platformio`。
