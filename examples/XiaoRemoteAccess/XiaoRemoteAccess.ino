/*
 * A Seeed Studio XIAO ESP32 (C3, C5, C6 or S3), reachable from anywhere through
 * Pinscope: its web page at an HTTPS address, its log, a metric, crash
 * reports and firmware updates in the dashboard.
 *
 * Board: Tools > Board > esp32 > XIAO_ESP32C3, XIAO_ESP32C5, XIAO_ESP32C6 or
 * XIAO_ESP32S3 (esp32 3.x or 4.x). If an antenna came with the board, press
 * it onto the board's U.FL connector until it clicks.
 * Optional wiring: an LED with a 220 ohm resistor from D2 to GND, and a
 * push button from D1 to GND (it crashes the firmware on purpose, so you
 * can see a crash report).
 *
 * Fill in your WiFi and the project key (dashboard: Connect a device),
 * upload, and open the device from the dashboard.
 */
#include <WebServer.h>
#include <WiFi.h>
#include <pinscope.h>

const char *WIFI_SSID = "your-network";
const char *WIFI_PASSWORD = "your-password";
const char *PINSCOPE_KEY = "psk_...";  // Connect a device, in the dashboard

// XIAO pin names, the same on every XIAO.
const int LED_PIN = D2;     // an LED with a 220 ohm resistor to GND
const int BUTTON_PIN = D1;  // a button to GND

#if CONFIG_IDF_TARGET_ESP32C6
const char *BOARD = "XIAO ESP32-C6";
const char *DEVICE_NAME = "xiao-esp32-c6";
#elif CONFIG_IDF_TARGET_ESP32C5
const char *BOARD = "XIAO ESP32-C5";
const char *DEVICE_NAME = "xiao-esp32-c5";
#elif CONFIG_IDF_TARGET_ESP32S3
const char *BOARD = "XIAO ESP32-S3";
const char *DEVICE_NAME = "xiao-esp32-s3";
#else
const char *BOARD = "XIAO ESP32-C3";
const char *DEVICE_NAME = "xiao-esp32-c3";
#endif

WebServer server(80);
bool ledOn = false;

// Each line goes to the serial monitor and to the dashboard's log.
void logLine(const char *fmt, ...) {
  char line[160];
  va_list args;
  va_start(args, fmt);
  int n = vsnprintf(line, sizeof(line) - 1, fmt, args);
  va_end(args);
  if (n < 0) return;
  if (n > (int)sizeof(line) - 2) n = sizeof(line) - 2;
  line[n++] = '\n';
  Serial.write(line, n);
  pinscope_log(line, n);
}

void sendPage() {
  String page =
      "<!doctype html><meta name=viewport content='width=device-width'>"
      "<title>BOARD</title>"
      "<style>body{font:18px sans-serif;text-align:center;margin-top:3em}"
      "a{display:inline-block;padding:.6em 1.4em;color:#fff;text-decoration:none;"
      "background:LED_BG;border-radius:8px}</style>"
      "<h1>BOARD</h1><p>Uptime: UPTIME s</p>"
      "<p><a href='/toggle'>LED is LED_TEXT</a></p>";
  page.replace("LED_BG", ledOn ? "#0a7183" : "#555");
  page.replace("LED_TEXT", ledOn ? "on" : "off");
  page.replace("UPTIME", String(millis() / 1000));
  page.replace("BOARD", BOARD);
  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(".");
  }
  Serial.println(" connected");

  server.on("/", sendPage);
  server.on("/toggle", [] {
    ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn);
    logLine("LED turned %s from the web page", ledOn ? "on" : "off");
    server.sendHeader("Location", "/");
    server.send(303);
  });
  server.begin();

  pinscope_config_t config = {};
  config.project_key = PINSCOPE_KEY;
  config.device_name = DEVICE_NAME;
  config.firmware_version = "1.0.0";
  pinscope_start(&config);
  Serial.println("Pinscope started: open your dashboard");
}

void loop() {
  server.handleClient();

  static uint32_t last;
  if (millis() - last >= 10000) {
    last = millis();
    float temperature = temperatureRead();  // the chip's own sensor; put yours here
    pinscope_metric("temperature", temperature);
    logLine("temperature %.1f C", temperature);
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    logLine("button pressed: crashing on purpose");
    delay(100);
    volatile int *nowhere = nullptr;
    *nowhere = 42;  // the crash report shows this line
  }
  delay(2);
}
