#pragma once

#define FIRMWARE_VERSION  "0.2.0"

// v1 原理图建议 GPIO。拿到具体 ESP32-S3-CAM 后，以板上丝印和卖家资料为准。
#define PIN_I2C_SDA       8
#define PIN_I2C_SCL       9
#define PIN_WS2812        18
#define PIN_I2S_BCLK      4
#define PIN_I2S_WS        5
#define PIN_I2S_MIC_SD    6
#define PIN_I2S_AMP_DIN   7
#define PIN_STATUS_LED    48

#define OLED_WIDTH        128
#define OLED_HEIGHT       64
#define OLED_I2C_ADDR     0x3C
#define SHT31_I2C_ADDR    0x44

#define LED_COUNT         16
#define WATCHDOG_SECONDS  8
#define SENSOR_PERIOD_MS  2000
#define DISPLAY_PERIOD_MS 500
#define WEB_PERIOD_MS     100

// 留空时启动 SoftAP。填入家庭 Wi-Fi 后优先连接路由器。
#define WIFI_SSID         ""
#define WIFI_PASSWORD     ""
#define AP_PASSWORD       "change-me-now"
