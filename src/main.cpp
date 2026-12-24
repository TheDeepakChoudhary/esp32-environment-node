#include <Arduino.h>
#include <DHT.h>
#include <PubSubClient.h>
#include <WiFi.h>

#include "config.h"

namespace {
constexpr uint8_t DHT_PIN = 4;
constexpr uint8_t MQ_PIN = 34;
constexpr uint8_t LED_PIN = 2;
constexpr uint8_t DHT_TYPE = DHT22;
constexpr unsigned long SAMPLE_INTERVAL_MS = 5000;
constexpr unsigned long RECONNECT_INTERVAL_MS = 5000;
constexpr float FILTER_ALPHA = 0.28F;

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long lastSampleAt = 0;
unsigned long lastReconnectAttemptAt = 0;
float filteredAirQuality = NAN;

void connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.printf("[wifi] connecting to %s", WIFI_SSID);
  for (uint8_t attempt = 0; attempt < 30 && WiFi.status() != WL_CONNECTED; ++attempt) {
    delay(250);
    Serial.print('.');
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " timeout");
}

bool connectMqtt() {
  if (mqtt.connected()) return true;
  const unsigned long now = millis();
  if (now - lastReconnectAttemptAt < RECONNECT_INTERVAL_MS) return false;
  lastReconnectAttemptAt = now;

  const String clientId = String(DEVICE_ID) + '-' + String(static_cast<uint32_t>(ESP.getEfuseMac()), HEX);
  const bool connected = mqtt.connect(clientId.c_str());
  Serial.println(connected ? "[mqtt] connected" : "[mqtt] connection failed");
  return connected;
}

int readFilteredAirQuality() {
  const int raw = analogRead(MQ_PIN);
  if (isnan(filteredAirQuality)) filteredAirQuality = raw;
  filteredAirQuality = FILTER_ALPHA * raw + (1.0F - FILTER_ALPHA) * filteredAirQuality;
  return static_cast<int>(roundf(filteredAirQuality));
}

void sampleAndPublish() {
  const float temperature = dht.readTemperature();
  const float humidity = dht.readHumidity();
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("[sensor] DHT read failed; sample skipped");
    digitalWrite(LED_PIN, LOW);
    return;
  }

  const int airQuality = readFilteredAirQuality();
  char payload[256];
  snprintf(payload, sizeof(payload),
           "{\"device_id\":\"%s\",\"temperature_c\":%.2f,\"humidity_pct\":%.2f,"
           "\"air_quality_raw\":%d,\"rssi_dbm\":%d,\"uptime_s\":%lu}",
           DEVICE_ID, temperature, humidity, airQuality, WiFi.RSSI(), millis() / 1000UL);

  const bool published = mqtt.connected() && mqtt.publish(MQTT_TOPIC, payload, true);
  Serial.printf("[telemetry] %s %s\n", payload, published ? "published" : "offline");
  digitalWrite(LED_PIN, published ? HIGH : LOW);
}
}  // namespace

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12);
  dht.begin();
  connectWifi();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWifi();
  connectMqtt();
  mqtt.loop();

  const unsigned long now = millis();
  if (now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;
    sampleAndPublish();
  }
  delay(5);
}
