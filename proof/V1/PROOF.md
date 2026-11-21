# V1 Build and Testing Proof

Build/test date: October 10-12, 2026

## Testing

| Check | Expected | Measured | Result |
|-------|----------|----------|--------|
| 5V rail (TPS62163) | 5.0V | 4.7v | pass |
| 3.3V rail (TLV75733) | 3.3V | 3.2v | pass |
| 3.3VP rail (TLV75733) | 3.3V | 3.3v | pass |
| USB-C enumeration (FT231XS) | enumerates | fail | fail |
| Mega bootloader and blink | uploads and runs | icsp | pass |
| ESP32 flash and boot | flashes and boots | blinky blink | pass |
| Mega I2C (FM24C64C, 0x50) | detected | untested | untested |
| ESP32 I2C (SCD41 0x62, BME680 0x76, DS3231M 0x68) | detected | untested | untested |
| LSM6DSL over SPI3 | WHO_AM_I matches | untested | untested |
| microSD | mounts | fits | untested |
| WS2812B chain | all 8 LEDs light | rainbows | pass |
| Mega header continuity | matches Mega pinout | shields work | pass |

## Known issues

- FT231XS is apparently 3.3v and fried itself
- No easy way to program ESP32
- Some parts untested
- Sensors right next to main buck converter

## Media

| File | What it shows |
|------|---------------|
| `image/board_arrived.jpg` | Bare PCB after it arrived from the fab |
| `image/board_with_parts.jpg` | Components placed on the board before reflow |
| `image/board_with_bridging.jpg` | Solder bridges and touch-ups on the assembled board |
| `image/board_on_mat.jpg` | Assembled board on the work mat |
| `image/board_in_hand.jpg` | Assembled board held in hand for a size check |
| `image/board_turns_on.jpg` | First power-up |
| `image/board_headers.jpg` | Soldered through-hole headers |
| `image/board_microsd_slot.jpg` | microSD slot before soldering |
| `image/board_microsd_slot_soldered.jpg` | microSD slot after soldering |
| `image/board_esp32_header.jpg` | ESP32 programming header |
| `image/board_esp32_programming.jpg` | ESP32 being flashed |
| `image/board_esp32_upload_issues.jpg` | PlatformIO upload failure while flashing the ESP32 |
| `image/board_neopixel_purple.jpg` | WS2812B LEDs lit purple |
| `image/board_neopixels_red.jpg` | WS2812B LEDs lit red |
| `image/board_compare.jpg` | Board size comparison |
| `image/board_compare_with_mega2560.jpg` | Size comparison with a real Arduino Mega 2560 |
| `image/board_compare_with_other_projects.jpg` | Size comparison alongside other project boards |
| `video/board_d13_blink.mp4` | D13 blink test |
| `video/board_neopixel.mp4` | Neopixel test |
| `video/board_neopixels.mp4` | Neopixel chain test |

Build photos go in `image/`, and test/demo videos go in `video/`.
