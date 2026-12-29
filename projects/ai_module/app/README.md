# AI service entry point

这里放置 Linux SBC 上运行的 AI 服务。服务输出统一的事件和意图消息，例如 `cry_detected`、`person_seen`、`say_text` 和 `motion_intent`。

`motion_intent` 只能作为请求发送给 ESP32，不能绕过底盘安全控制器直接驱动电机。
