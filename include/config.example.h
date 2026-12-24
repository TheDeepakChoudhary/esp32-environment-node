#pragma once

// Copy this file to config.h. Never commit real passwords.
constexpr char WIFI_SSID[] = "YOUR_WIFI_NAME";
constexpr char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
constexpr char MQTT_HOST[] = "broker.hivemq.com";
constexpr unsigned int MQTT_PORT = 1883;
constexpr char MQTT_TOPIC[] = "sai-lab/environment/telemetry";
constexpr char DEVICE_ID[] = "esp32-env-01";
