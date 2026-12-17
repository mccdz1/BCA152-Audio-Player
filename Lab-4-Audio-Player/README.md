# Lab 4 · Animal audio player

**Default board: ESP32-WROOM-32 DevKit, 4 MB flash** (PlatformIO environment `wroom`). For button testing, the three buttons and serial monitor are enough. Keep any previously overheated display disconnected until inspected or replaced. The MAX98357A is optional. Leave both speaker outputs open. The firmware sends audio to those pins even when the amplifier is absent. Playback and controls remain visible.

![WROOM breadboard layout](wroom-wiring.png)

The default WROOM build uses the ST7789 color driver at 4 MHz with a 150 ms wait after reset. It sends color bars for 2.5 seconds, then Dog. The serial log confirms that the ESP32 sent the image. It cannot detect a connected display or verify its power.

For a separate 128×64 SPI SSD1306 module, use the optional `wroom_oled` environment. For an SH1106 in that environment, keep `-DLAB4_OLED` and add `-DLAB4_SH1106` to its build flags. See the [alternate preview](oled-preview.png).

The original BOX-Lite lab is adapted here with an external screen and synthesized three-second clips. No SD card or Wi-Fi is needed.

![Four playlist screens](preview.png)

## Run

Open **Lab 4 - Audio Player.code-workspace** in VS Code with PlatformIO. Use **Build** to compile without changing the board. **Upload and Monitor** replaces the current firmware, including Project 1 if you reuse its board. Use 115200 baud. The player boots paused on Dog at 20% volume.

| Mode | Left | Center | Right |
|---|---|---|---|
| Playlist | Previous | Play or pause | Next |
| Volume | Lower | Mute or unmute | Raise |

Double-click Center within 300 ms to switch modes. Red highlights the active control. Track changes stop playback. Press Center in playlist mode to start the new sound. Playback returns to Play after the clip ends. The white X indicates mute.

## WROOM breadboard steps

Disconnect power before wiring. Check the module labels and voltage ratings before connecting power. Pin numbers are GPIO numbers in include/pins.h.

Use the first 30 numbered rows. Keep the DevKit beside the breadboard. Follow the printed GPIO names. Each row connects A through E and separately F through J.

1. Route 3V3 to A27 and GND to A29. Connect E27 to the red rail and E29 to the negative rail. Bridge any breaks along each rail. Connect display VCC to red and GND to negative for a 3.3 V module. The seven-pin LCD has no separate BL pin.
2. Mount each four-leg momentary switch across the middle gap. Place the legs at E2/E4/F2/F4, E6/E8/F6/F8 and E10/E12/F10/F12. Route GPIO 32, 33 and 25 to A2, A6 and A10 respectively. Connect J4, J8 and J12 to the negative rail. Internal pull-ups are enabled.
3. For each display signal, add an E-to-F jumper in the same numbered row.

| ESP32 GPIO | Input hole | Bridge | Output hole | SPI LCD |
|---|---|---|---|---|
| 23 | A14 | E14–F14 | J14 | CS |
| 22 | A16 | E16–F16 | J16 | DC |
| 21 | A18 | E18–F18 | J18 | RST |
| 19 | A20 | E20–F20 | J20 | SDA / MOSI |
| 18 | A22 | E22–F22 | J22 | SCL / SCK |

For the silent check, start on Dog, press Right for Donkey, press Center to play and wait for Play to reappear. Double-click Center and adjust the bar with Left and Right. Check the 115200 baud log if the display stays dark.

## MAX98357A · optional for silent testing

Disconnect USB and amplifier power before changing wires. Move the previous BCLK jumper to GPIO 14. Connect the signal pins directly to the WROOM. Breadboard row 14 carries LCD CS from GPIO 23 and is unrelated to GPIO 14.

| MAX98357A | Connection |
|---|---|
| BCLK | GPIO 14 |
| LRC / WS | GPIO 26 |
| DIN | GPIO 27 |
| VIN | Regulated 5 V supply positive, separate from the LCD 3.3 V rail |
| GND | Common ground with the ESP32 and the 5 V supply negative |
| GAIN | Leave open for default gain |
| SD | Leave open if the module has an onboard pull-up. Otherwise check the module instructions. |
| SPK+ and SPK− | Leave both disconnected. Keep the cut earbuds disconnected. Neither output goes to ground. |

For the silent test, watch the screen and serial log. The audio pins are active even without a speaker. See the [MAX98357A breakout pinout](https://learn.adafruit.com/adafruit-max98357-i2s-class-d-mono-amp/pinouts).

## Alternate board

- The alternate S3 build remains available with `pio run -e esp32s3_n16r8`. Its button pins are 4/5/6, display CS/MOSI/SCK/DC/RST are 10/11/12/13/14 and audio BCLK/LRC/DIN are 15/16/17. The earlier earphone diagram is for separate S3 hardware only.

## Files and verification

- src/main.c handles the display, I²S and buttons. include/player.h contains the player state and audio rendering.
- tools/oled.py generates src/oled.bin with 32 monochrome pages for wroom_oled. src/screens.bin holds 16 RGB565 pages. src/sounds.bin holds four mono 16 kHz signed 16-bit little-endian clips. Both ship with the project. Run a clean build after replacing binary files.
- tools/demo.py optionally regenerates the demo files on macOS with Python, Pillow and Arial Bold. It overwrites the bundled files.
- From the project folder, run the host checks with `clang -std=c11 -Iinclude test/player_test.c -o /tmp/lab4-player-test && /tmp/lab4-player-test`.

On the board, check all four pictures and playback states, pause and resume mid-clip, test both volume limits, mute and unmute, then confirm automatic stop. Serial output reports each state change.

## Bench test

The [standalone WROOM pin check](diagnostics/wroom-audio-pins/README.md) passed for all four clips and both mute checks. The Lab 4 player was restored and booted on Dog at 20% volume. Amplifier output and audible playback are still pending.
