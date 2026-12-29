# AI module

独立的本地 AI 计算模块。该模块可以使用 Raspberry Pi Zero 2 W、二手 Raspberry Pi 4 或同级 Linux SBC，和 ESP32-S3-CAM 通过 USB 串口或 Wi-Fi 通信。

## 职责

- 语音转文字
- 本地语音命令解析
- 轻量视觉识别
- 哭声事件复核和事件摘要
- 本地语音合成
- 模型文件和事件日志管理

## 不负责

- 电机 PWM
- 编码器闭环
- 急停执行
- 腿部限位
- 电池保护

这些功能必须由 ESP32 底盘控制器和腿部控制器执行。

## 推荐硬件

成本优先使用二手 Raspberry Pi 4 或 Raspberry Pi Zero 2 W。需要增加 5V 稳压供电、MicroSD 卡、散热片和 USB 或 Wi-Fi 通信。

## 通信

默认使用 USB 串口，Wi-Fi 作为调试和升级接口。AI 模块只发送高层意图和状态事件，ESP32 必须在执行前完成限速、碰撞、限位、电流和急停检查。

## 目录

- `app/` AI 服务和协议适配
- `models/` 本地模型文件，不提交大模型二进制
- `config/` 模型和设备配置模板
- `tests/` 协议和安全边界测试
