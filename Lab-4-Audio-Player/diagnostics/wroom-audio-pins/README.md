# WROOM audio pin check

This standalone PlatformIO project measures the ESP32's I²S signals using its internal pulse counters. It uses a copy of the same four clips and audio settings as the Lab 4 player. No display or amplifier is needed.

1. With USB unplugged, set aside the peripherals and connect just the WROOM over USB.
2. Open this folder in PlatformIO. Build and upload the `wroom` environment. This temporarily replaces the application on the board.
3. Open the serial monitor at 115200 baud and press EN to start the test. It runs once in about 13 seconds.
4. Return to the [Lab 4 player](../../README.md) and upload its `wroom` environment to put the player back.

## Results from the bench test

| ESP32 signal | Expected | Observed |
|---|---|---|
| BCLK on GPIO 14 | 512 kHz | 511.86–511.90 kHz |
| LRC on GPIO 26 | 16 kHz | 15.98 kHz |
| DATA on GPIO 27 | Activity on Dog, Donkey, Goose and Sheep | All four passed |
| DATA when muted | No rising edges | Zero in both checks |

The measurements confirm activity at the ESP32 pins. The amplifier and speaker output still need a separate check.
