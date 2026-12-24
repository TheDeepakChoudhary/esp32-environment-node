"""Generate realistic ESP32 environment telemetry with only the Python standard library."""

from __future__ import annotations

import argparse
import json
import math
import random
import time
import urllib.request
from dataclasses import asdict, dataclass


@dataclass(frozen=True)
class Telemetry:
    device_id: str
    temperature_c: float
    humidity_pct: float
    air_quality_raw: int
    rssi_dbm: int
    uptime_s: int


def make_reading(index: int, *, seed: int = 42) -> Telemetry:
    rng = random.Random(seed + index)
    phase = index / 8.0
    return Telemetry(
        device_id="esp32-env-sim",
        temperature_c=round(26.0 + 1.7 * math.sin(phase) + rng.uniform(-0.18, 0.18), 2),
        humidity_pct=round(58.0 - 4.3 * math.sin(phase) + rng.uniform(-0.5, 0.5), 2),
        air_quality_raw=round(1250 + 95 * math.sin(phase / 2) + rng.uniform(-18, 18)),
        rssi_dbm=rng.randint(-68, -44),
        uptime_s=index * 5,
    )


def validate(reading: Telemetry) -> None:
    if not (-40.0 <= reading.temperature_c <= 85.0):
        raise ValueError("temperature is outside the DHT22 operating range")
    if not (0.0 <= reading.humidity_pct <= 100.0):
        raise ValueError("humidity must be between 0 and 100 percent")
    if not (0 <= reading.air_quality_raw <= 4095):
        raise ValueError("air-quality ADC value must fit the ESP32 12-bit ADC")


def post_json(endpoint: str, payload: dict[str, object]) -> None:
    request = urllib.request.Request(
        endpoint,
        data=json.dumps(payload).encode("utf-8"),
        headers={"Content-Type": "application/json"},
        method="POST",
    )
    with urllib.request.urlopen(request, timeout=3) as response:
        if response.status >= 300:
            raise RuntimeError(f"dashboard returned HTTP {response.status}")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--count", type=int, default=10, help="number of readings; 0 runs forever")
    parser.add_argument("--interval", type=float, default=1.0, help="seconds between readings")
    parser.add_argument("--endpoint", help="optional HTTP endpoint that accepts JSON telemetry")
    args = parser.parse_args()

    index = 0
    while args.count == 0 or index < args.count:
        reading = make_reading(index)
        validate(reading)
        payload = asdict(reading)
        print(json.dumps(payload), flush=True)
        if args.endpoint:
            try:
                post_json(args.endpoint, payload)
            except Exception as exc:  # A simulator should keep producing data if the server is down.
                print(f"warning: {exc}")
        index += 1
        if args.count == 0 or index < args.count:
            time.sleep(max(0.0, args.interval))


if __name__ == "__main__":
    main()
