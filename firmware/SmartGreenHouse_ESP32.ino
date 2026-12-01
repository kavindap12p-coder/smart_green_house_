/*
 * Smart Green House — ESP32 Firmware (Wi-Fi JSON API + 115200 Baud USB Serial)
 * Developers: Pasindu Kavinda, Chathura Gayanath, Nipun Sampath, Harsha Eranda
 */

#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// GPIO Pin Definitions
#define PIN_DHT11       4
#define PIN_TRIG        5
#define PIN_ECHO        18
#define PIN_FLAME       15
#define PIN_SOIL_ADC    34
#define PIN_LDR_ADC     35

#define RELAY_PUMP      25
#define RELAY_MIST      26
#define RELAY_FAN       27
#define RELAY_UV        33

WebServer server(80);

float tempC = 29.4;
float pressHpa = 1013.0;
int humPct = 65;
int soilPct = 43;
int tankPct = 78;
float solarVolt = 6.8;
float batVolt = 3.9;
bool fireDetected = false;

bool pumpState = true;
bool mistState = true;
bool fanState = true;
bool uvState = true;

void sendCorsHeaders() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

String buildTelemetryJson() {
  String json = "{";
  json += "\"temp\":" + String(tempC, 1) + ",";
  json += "\"press\":" + String(pressHpa, 0) + ",";
  json += "\"hum\":" + String(humPct) + ",";
  json += "\"soil\":" + String(soilPct) + ",";
  json += "\"tank\":" + String(tankPct) + ",";
  json += "\"solar\":" + String(solarVolt, 1) + ",";
  json += "\"bat\":" + String(batVolt, 1) + ",";
  json += "\"fire\":" + String(fireDetected ? "true" : "false") + ",";
  json += "\"pump\":" + String(pumpState ? "true" : "false") + ",";
  json += "\"mist\":" + String(mistState ? "true" : "false") + ",";
  json += "\"fan\":" + String(fanState ? "true" : "false") + ",";
  json += "\"uv\":" + String(uvState ? "true" : "false");
  json += "}";
  return json;
}

void handleTelemetry() {
  sendCorsHeaders();
  server.send(200, "application/json", buildTelemetryJson());
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_FLAME, INPUT);
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_MIST, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_UV, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
    delay(250);
  }

  server.on("/telemetry", HTTP_GET, handleTelemetry);
  server.on("/telemetry", HTTP_OPTIONS, []() { sendCorsHeaders(); server.send(204); });
  server.begin();
}

void loop() {
  server.handleClient();

  int rawSoil = analogRead(PIN_SOIL_ADC);
  soilPct = constrain(map(rawSoil, 4095, 1200, 0, 100), 0, 100);

  int rawLdr = analogRead(PIN_LDR_ADC);
  solarVolt = 4.5 + (rawLdr / 4095.0) * 2.5;
  fireDetected = (digitalRead(PIN_FLAME) == LOW);

  digitalWrite(RELAY_PUMP, pumpState ? HIGH : LOW);
  digitalWrite(RELAY_MIST, mistState ? HIGH : LOW);
  digitalWrite(RELAY_FAN, fanState ? HIGH : LOW);
  digitalWrite(RELAY_UV, uvState ? HIGH : LOW);

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 1500) {
    lastPrint = millis();
    Serial.println(buildTelemetryJson());
  }
}
