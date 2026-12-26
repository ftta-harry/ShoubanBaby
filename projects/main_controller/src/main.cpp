#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_SHT31.h>
#include <Adafruit_NeoPixel.h>
#include "esp_task_wdt.h"
#include "esp_idf_version.h"
#include "soc/soc_caps.h"
#include "config.h"

Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
Adafruit_SHT31 sht31 = Adafruit_SHT31();
Adafruit_NeoPixel leds(LED_COUNT, PIN_WS2812, NEO_GRB + NEO_KHZ800);
WebServer server(80);

struct DeviceState {
  const char* firmware_version = FIRMWARE_VERSION;
  float temperature = NAN;
  float humidity = NAN;
  bool sht31_ok = false;
  bool oled_ok = false;
  bool wifi_ok = false;
  bool audio_ready = false;
  bool camera_ready = false;
  uint32_t uptime_s = 0;
  uint32_t loop_count = 0;
  uint32_t sensor_error_count = 0;
  uint32_t sensor_last_ok_s = 0;
  String network_mode = "offline";
  String ip_address = "0.0.0.0";
  String last_event = "boot";
} state;

uint32_t lastSensorMs = 0;
uint32_t lastDisplayMs = 0;
uint32_t lastWebMs = 0;
bool watchdog_ready = false;

void feedWatchdog() {
  if (watchdog_ready) esp_task_wdt_reset();
}

void initWatchdog() {
#if ESP_IDF_VERSION_MAJOR >= 5
  esp_task_wdt_config_t cfg = {};
  cfg.timeout_ms = WATCHDOG_SECONDS * 1000;
  cfg.idle_core_mask = (1 << SOC_CPU_CORES_NUM) - 1;
  cfg.trigger_panic = true;
  esp_err_t init_result = esp_task_wdt_init(&cfg);
#else
  esp_err_t init_result = esp_task_wdt_init(WATCHDOG_SECONDS, true);
#endif
  // Arduino core may already have initialized the task watchdog. In that case
  // subscribing the current task is still sufficient for this firmware.
  if (init_result == ESP_OK || init_result == ESP_ERR_INVALID_STATE) {
    esp_err_t add_result = esp_task_wdt_add(NULL);
    watchdog_ready = add_result == ESP_OK || add_result == ESP_ERR_INVALID_STATE;
  }
  if (!watchdog_ready) Serial.printf("watchdog init failed: %d\n", init_result);
}

void setStatusColor(uint8_t r, uint8_t g, uint8_t b) {
  for (uint16_t i = 0; i < LED_COUNT; ++i) leds.setPixelColor(i, leds.Color(r, g, b));
  leds.show();
}

void initDisplay() {
  state.oled_ok = display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR);
  if (!state.oled_ok) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Shouban Baby");
  display.println("Starting...");
  display.display();
}

void initSensors() {
  state.sht31_ok = sht31.begin(SHT31_I2C_ADDR);
  if (state.sht31_ok) sht31.heater(false);
}

void initAudio() {
  // 这里只完成软件状态占位。INMP441/MAX98357A 的 I2S 初始化需要
  // 根据实际板卡是否占用 GPIO、是否使用 Arduino I2S API 再接入。
  state.audio_ready = false;
}

void initCamera() {
  // OV2640 摄像头驱动单独放入 camera_app.cpp，待确认具体 ESP32-S3-CAM FFC 定义后启用。
  state.camera_ready = false;
}

void readSensors() {
  // Retry initialization so a sensor that is plugged in after boot can be
  // detected without requiring a reset.
  if (!state.sht31_ok) {
    state.sht31_ok = sht31.begin(SHT31_I2C_ADDR);
    if (state.sht31_ok) {
      sht31.heater(false);
      state.last_event = "sensor_recovered";
    } else {
      state.sensor_error_count++;
      state.last_event = "sensor_missing";
    }
    return;
  }
  float t = sht31.readTemperature();
  float h = sht31.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    state.temperature = t;
    state.humidity = h;
    state.sensor_last_ok_s = state.uptime_s;
    state.last_event = "sensor_ok";
  } else {
    state.sensor_error_count++;
    state.sht31_ok = false;
    state.last_event = "sensor_read_error";
  }
}

void drawDisplay() {
  if (!state.oled_ok) return;
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Shouban Baby");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 16);
  display.print("T: ");
  if (isnan(state.temperature)) display.println("--.- C");
  else { display.print(state.temperature, 1); display.println(" C"); }
  display.setCursor(0, 28);
  display.print("RH: ");
  if (isnan(state.humidity)) display.println("--.- %");
  else { display.print(state.humidity, 1); display.println(" %"); }
  display.setCursor(0, 42);
  display.print("CAM "); display.print(state.camera_ready ? "OK" : "WAIT");
  display.print("  AUD "); display.println(state.audio_ready ? "OK" : "WAIT");
  display.setCursor(0, 54);
  display.print("Uptime "); display.print(state.uptime_s); display.print("s");
  display.display();
}

String jsonStatus() {
  String s = "{";
  s += "\"firmware_version\":\"" + String(state.firmware_version) + "\"";
  s += ",\"temperature\":" + (isnan(state.temperature) ? String("null") : String(state.temperature, 2));
  s += ",\"humidity\":" + (isnan(state.humidity) ? String("null") : String(state.humidity, 2));
  s += ",\"sht31_ok\":" + String(state.sht31_ok ? "true" : "false");
  s += ",\"oled_ok\":" + String(state.oled_ok ? "true" : "false");
  s += ",\"wifi_ok\":" + String(state.wifi_ok ? "true" : "false");
  s += ",\"network_mode\":\"" + state.network_mode + "\"";
  s += ",\"ip_address\":\"" + state.ip_address + "\"";
  s += ",\"camera_ready\":" + String(state.camera_ready ? "true" : "false");
  s += ",\"audio_ready\":" + String(state.audio_ready ? "true" : "false");
  s += ",\"watchdog_ready\":" + String(watchdog_ready ? "true" : "false");
  s += ",\"uptime_s\":" + String(state.uptime_s);
  s += ",\"loop_count\":" + String(state.loop_count);
  s += ",\"sensor_error_count\":" + String(state.sensor_error_count);
  s += ",\"sensor_last_ok_s\":" + String(state.sensor_last_ok_s);
  s += ",\"last_event\":\"" + state.last_event + "\"}";
  return s;
}

void sendJson(int statusCode, const String& body) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(statusCode, "application/json", body);
}

uint8_t colorArg(const char* name, uint8_t fallback) {
  if (!server.hasArg(name)) return fallback;
  long value = server.arg(name).toInt();
  if (value < 0) return 0;
  if (value > 255) return 255;
  return static_cast<uint8_t>(value);
}

void handleHealth() {
  const bool sensor_sample_ok = state.sht31_ok && !isnan(state.temperature) && !isnan(state.humidity);
  const bool healthy = state.wifi_ok && state.oled_ok && sensor_sample_ok && watchdog_ready;
  String body = "{\"ok\":" + String(healthy ? "true" : "false") +
                ",\"sht31_ok\":" + String(state.sht31_ok ? "true" : "false") +
                ",\"sensor_sample_ok\":" + String(sensor_sample_ok ? "true" : "false") +
                ",\"oled_ok\":" + String(state.oled_ok ? "true" : "false") +
                ",\"wifi_ok\":" + String(state.wifi_ok ? "true" : "false") +
                ",\"watchdog_ready\":" + String(watchdog_ready ? "true" : "false") + "}";
  sendJson(healthy ? 200 : 503, body);
}

void handleLed() {
  const uint8_t r = colorArg("r", 0);
  const uint8_t g = colorArg("g", 30);
  const uint8_t b = colorArg("b", 80);
  setStatusColor(r, g, b);
  state.last_event = "led_set";
  String body = "{\"ok\":true,\"r\":" + String(r) +
                ",\"g\":" + String(g) + ",\"b\":" + String(b) + "}";
  sendJson(200, body);
}

void handleNotFound() {
  sendJson(404, "{\"error\":\"not_found\"}");
}

void handleRoot() {
  String html = "<html><meta charset='utf-8'><title>守伴 Baby</title>";
  html += "<style>body{font-family:sans-serif;max-width:680px;margin:2em auto}pre{background:#f1f5f9;padding:1em}</style>";
  html += "<h1>守伴 Baby</h1><p>ESP32-S3-CAM 软件基线</p><pre id='s'>loading</pre>";
  html += "<script>const status=document.getElementById('s');const refresh=()=>fetch('/api/status').then(r=>r.json()).then(x=>status.textContent=JSON.stringify(x,null,2));refresh();setInterval(refresh,1000)</script></html>";
  server.send(200, "text/html; charset=utf-8", html);
}

void initNetwork() {
  WiFi.mode(WIFI_STA);
  if (strlen(WIFI_SSID) > 0) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
      delay(100);
      feedWatchdog();
    }
  }
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.mode(WIFI_AP);
    const bool ap_ok = WiFi.softAP("Shouban-Baby", AP_PASSWORD);
    state.wifi_ok = ap_ok;
    state.network_mode = ap_ok ? "ap" : "offline";
    state.ip_address = ap_ok ? WiFi.softAPIP().toString() : "0.0.0.0";
    state.last_event = ap_ok ? "softap_ready" : "network_error";
  } else {
    state.wifi_ok = true;
    state.network_mode = "sta";
    state.ip_address = WiFi.localIP().toString();
    state.last_event = "wifi_ready";
  }
  server.on("/", handleRoot);
  server.on("/api/status", [](){ sendJson(200, jsonStatus()); });
  server.on("/api/health", handleHealth);
  server.on("/api/led", HTTP_POST, handleLed);
  server.onNotFound(handleNotFound);
  server.begin();
}

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_STATUS_LED, OUTPUT);
  digitalWrite(PIN_STATUS_LED, HIGH);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  leds.begin();
  leds.setBrightness(32);
  setStatusColor(0, 0, 20);
  initWatchdog();
  initDisplay();
  initSensors();
  initAudio();
  initCamera();
  initNetwork();
  setStatusColor(0, 30, 0);
  drawDisplay();
  Serial.println("Shouban Baby firmware started");
}

void loop() {
  feedWatchdog();
  const uint32_t now = millis();
  state.uptime_s = now / 1000;
  state.loop_count++;
  if (now - lastSensorMs >= SENSOR_PERIOD_MS) { lastSensorMs = now; readSensors(); }
  if (now - lastDisplayMs >= DISPLAY_PERIOD_MS) { lastDisplayMs = now; drawDisplay(); }
  if (now - lastWebMs >= WEB_PERIOD_MS) { lastWebMs = now; server.handleClient(); }
  delay(2);
}
