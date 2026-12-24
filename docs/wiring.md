# Wiring and electrical safety

## DHT22

```text
DHT22 VCC  -> ESP32 3V3
DHT22 DATA -> ESP32 GPIO 4
DHT22 GND  -> ESP32 GND
```

Place a 10 kΩ pull-up resistor between DATA and 3V3 if your sensor board does not already include one.

## MQ-series analogue module

MQ modules often use a 5 V heater and may produce an analogue output above the ESP32's safe input voltage. Do not connect a 5 V analogue output directly to GPIO 34.

Use a voltage divider sized so the maximum input stays at or below 3.3 V. For a 5 V maximum signal, a 10 kΩ upper resistor and 20 kΩ lower resistor produce about 3.33 V. Measure the actual output with a multimeter before connecting the ESP32.

```text
MQ AO -- 10 kΩ --+-- ESP32 GPIO 34
                 |
                20 kΩ
                 |
                GND
```

The raw ADC number in this project is a relative indicator, not an accurate gas concentration. A trustworthy ppm reading requires sensor-specific calibration, temperature/humidity compensation, and the correct load resistance.
