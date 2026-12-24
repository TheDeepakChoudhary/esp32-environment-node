import pathlib
import sys
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "simulator"))

from device_simulator import Telemetry, make_reading, validate  # noqa: E402


class TelemetryTests(unittest.TestCase):
    def test_generator_is_deterministic_and_valid(self):
        first = make_reading(7)
        self.assertEqual(first, make_reading(7))
        validate(first)
        self.assertEqual(first.device_id, "esp32-env-sim")

    def test_invalid_humidity_is_rejected(self):
        invalid = Telemetry("test", 25.0, 120.0, 1000, -50, 0)
        with self.assertRaises(ValueError):
            validate(invalid)

    def test_adc_range_is_realistic(self):
        values = [make_reading(index).air_quality_raw for index in range(100)]
        self.assertTrue(all(0 <= value <= 4095 for value in values))
        self.assertGreater(max(values) - min(values), 50)


if __name__ == "__main__":
    unittest.main()
