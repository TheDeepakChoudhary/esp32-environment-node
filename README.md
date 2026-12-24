# ESP32 Smart Environment Node

A portfolio-ready embedded systems project that measures temperature, humidity, and air-quality level, then publishes clean JSON telemetry over MQTT. It is designed for an ESP32, DHT22, and an analogue MQ-series gas sensor.

> Project status: firmware and desktop simulator are complete. Physical sensor calibration and board validation are the next hardware steps.

## What this demonstrates

- Non-blocking embedded firmware in C++
- Sensor sampling, filtering, and fault handling
- Wi-Fi and MQTT reconnect logic
- Structured telemetry for dashboards and cloud services
- Host-side simulation and automated payload tests

## Hardware

| Part | Connection |
|---|---|
| DHT22 VCC | ESP32 3V3 |
| DHT22 DATA | GPIO 4 with 10 kΩ pull-up |
| DHT22 GND | GND |
| MQ analogue output | GPIO 34 through a safe voltage divider |
| Status LED | GPIO 2 |

See [docs/wiring.md](docs/wiring.md) before connecting the MQ module—many modules output 5 V, which is unsafe for an ESP32 ADC pin.

## Quick start: firmware

1. Install [PlatformIO](https://platformio.org/).
2. Copy `include/config.example.h` to `include/config.h` and enter your Wi-Fi/MQTT settings.
3. Build and upload:

```bash
pio run
pio run --target upload
pio device monitor
```

The device publishes to `sai-lab/environment/telemetry`:

```json
{"device_id":"esp32-env-01","temperature_c":26.4,"humidity_pct":58.2,"air_quality_raw":1320,"rssi_dbm":-54,"uptime_s":83}
```

## Quick start: no hardware required

```bash
python simulator/device_simulator.py --count 5 --interval 0.1
python -m unittest discover -s tests -v
```

Use `--endpoint http://localhost:8000/api/telemetry` to send simulated readings to a compatible dashboard.

## Repository map

```text
src/main.cpp                 ESP32 firmware
include/config.example.h     Safe configuration template
simulator/device_simulator.py Desktop telemetry simulator
tests/test_payload.py        Payload validation tests
docs/wiring.md               Wiring and safety notes
```

## Next hardware milestones

- Calibrate the MQ sensor in clean air and record its baseline.
- Compare DHT22 readings with a known reference.
- Add deep sleep and measure average current.
- Integrate with the IoT Telemetry Dashboard project.

## License

MIT
