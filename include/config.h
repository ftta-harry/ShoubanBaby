#pragma once

#define FIRMWARE_VERSION  "0.2.0"

// v1 原理图建议 GPIO。拿到具体 ESP32-S3-CAM 后，以板上丝印和卖家资料为准。
#define PIN_I2C_SDA       41
#define PIN_I2C_SCL       40
#define PIN_WS2812        47
#define PIN_I2S_BCLK      14
#define PIN_I2S_WS        19
#define PIN_I2S_MIC_SD    20
#define PIN_I2S_AMP_DIN   39
#define PIN_STATUS_LED    48

// ESP32-S3-CAM OV2640 FFC pin map for the S3-N16R8 board.
#define CAM_PIN_PWDN      -1
#define CAM_PIN_RESET     -1
#define CAM_PIN_XCLK      15
#define CAM_PIN_SIOD       4
#define CAM_PIN_SIOC       5
#define CAM_PIN_D7        16
#define CAM_PIN_D6        17
#define CAM_PIN_D5        18
#define CAM_PIN_D4        12
#define CAM_PIN_D3        10
#define CAM_PIN_D2         8
#define CAM_PIN_D1         9
#define CAM_PIN_D0        11
#define CAM_PIN_VSYNC      6
#define CAM_PIN_HREF       7
#define CAM_PIN_PCLK      13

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
