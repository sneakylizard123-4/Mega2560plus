# Mega 2560+ V2

A beefed up Arduino Mega 2560 with an ESP32 coprocessor and onboard sensors

![V2 board render](blender/purple.png)

Mega 2560+ is a Mega 2560 with the breakout boards I kept adding already on the PCB. It keeps the Mega outline, headers, and pinout, so existing shields still fit, and adds an environmental sensor, an IMU, an RTC, storage, and an ESP32-S3 for WiFi and Bluetooth.

## Why I built this

I kept using a Mega with a pile of breakout boards, and it got super messy and it was fragile. I wanted one board that already knows the room around it and can talk to the network. The Mega runs the project and keeps Arduino compatibility, and the ESP32-S3 handles wireless and sensor polling.

## V2 status

V1 was fabricated, built, and tested in October 2026. The build and test results are in [proof/V1/PROOF.md](proof/V1/PROOF.md). Bring-up found a few problems, so V2 is a respin of the same board rather than a new design.

What V2 changes:

- USB-UART: the FT231XS is a 3.3V part and died on V1, so USB never enumerated. V2 uses an FT232RL on the 5V rail and gives it its own USB-C port.
- ESP32 programming: V1 needed manual boot-mode setup. V2 uses the ESP32-S3-MINI-1U and wires its native USB to a second USB-C port.
- Sensor placement: V1 put the sensors next to the buck converter. V2 moves them away from the switching node.
- Sensors: V2 drops the SCD41. The BME680 already covers temperature, humidity, pressure, and gas, and the SCD41 was the most expensive part on V1.
- LEDs: V2 replaces the 8 WS2812B LEDs with a 5x5 grid of 25 and adds 12 single-color indicator LEDs.
- Test coverage: Mega I2C, ESP32 I2C, the IMU, and the microSD slot were never tested on V1.

The outline, headers, and Mega pinout do not change. The V2 schematic is drawn, the board is re-annotated, and the PCB is rerouted. V2 has not been fabricated or tested yet, so the build notes below are still V1.

## Key features

- ATmega2560-16A main MCU, same chip and pinout as the Arduino Mega 2560
- ESP32-S3-MINI-1U co-processor with 8MB flash
- BME680 temperature, humidity, pressure, and air quality sensor
- LSM6DSL 6-axis IMU
- DS3231M RTC with CR2032 backup
- FM24C64B FRAM and W25Q128JVSIQ SPI flash
- Dual USB-C: FT232RL USB-UART for the Mega and native USB for the ESP32-S3, with USBLC6 ESD protection
- microSD slot
- 25x WS2812B-2020 in a 5x5 grid, plus 12 single-color indicator LEDs
- TPS62163 buck and two TLV75733 LDOs, barrel jack or either USB-C input, reverse polarity protection
- SN74LVC1T45 level translators between the 5V Mega and the 3.3V ESP32
- 53.3 x 101.6 mm, 6-layer PCB, same outline and headers as the Mega

## How it works

| Block | Part | Role |
|-------|------|------|
| Main MCU | ATmega2560-16A | Runs user sketches, Arduino Mega compatible |
| Co-processor | ESP32-S3-MINI-1U | WiFi, Bluetooth, sensor polling |
| Environment | BME680 | Temperature, humidity, pressure, VOC |
| IMU | LSM6DSL | 6-axis accelerometer and gyro over SPI |
| RTC | DS3231M | Battery-backed real time clock |
| Storage | FM24C64B, W25Q128JVSIQ | FRAM for frequent writes, SPI flash for bulk data |
| USB-UART | FT232RL | Programming and serial for the Mega |
| ESP32 USB | ESP32-S3 native USB | Programming and serial for the ESP32 |
| Power | TPS62163, 2x TLV75733 | 5V buck, 3.3V and 3.3VP LDO rails |
| Level shift | 2x SN74LVC1T45 | UART between the 5V Mega and the 3.3V ESP32 |

### Power tree

Power comes in from the barrel jack or either USB-C port. The barrel jack goes through reverse polarity protection and the TPS62163 buck to make the 5V rail. Each USB-C port has a fuse and Schottky diode so it can also feed the 5V rail directly. Two TLV75733 LDOs make 3.3V for the ESP32 and logic, and 3.3VP for the sensor side. The Mega and its headers run at 5V, so the UART link to the ESP32 goes through SN74LVC1T45 translators.

## PCB design

The board is 53.3 x 101.6 mm, the same size and outline as an Arduino Mega 2560, with the standard header positions so shields fit. It is a 6-layer board with a signal, ground, power, ground, signal, signal stackup, which gives every trace a ground reference and a dedicated power layer for 5V and 3.3V.

PCB layout screenshots will be added here.

### Schematic

![Root schematic](images/V2/schematics/01-Root.png)

![USB-UART](images/V2/schematics/02-UsbUart.png)
![ESP32](images/V2/schematics/03-ESP32.png)
![Mega 2560](images/V2/schematics/04-MEGA2560.png)
![Power](images/V2/schematics/05-Power.png)
![Sensors](images/V2/schematics/06-Sensors.png)
![Peripherals](images/V2/schematics/07-Peripherals.png)
![Translator](images/V2/schematics/08-Translator.png)
![Headers](images/V2/schematics/09-Headers.png)

## Firmware

The firmware is a PlatformIO project in [firmware/](firmware/) with one environment per MCU:

| Env | Target | What it does |
|-----|--------|--------------|
| `mega2560` | ATmega2560-16A | USB-UART, FRAM test on I2C, Serial3 link to the ESP32 |
| `esp32s3` | ESP32-S3-MINI-1U | Sensor polling, SPI flash check, NeoPixel status, WiFi/BT ready |

Build with `pio run -e mega2560` and `pio run -e esp32s3`. The ESP32-S3 reads the I2C sensors, the LSM6DSL over SPI3, and the W25Q128 over SPI. See [firmware/README.md](firmware/README.md) for the pin map.

## Usage

Flash the Mega over the USB-C port next to the FT232RL. The ESP32-S3 is programmed over the second USB-C port, which is wired to its native USB.

The sensors and RTC on the ESP32 I2C bus use these addresses:

| Device | Bus | Address |
|--------|-----|---------|
| BME680 | I2C1 | 0x76 |
| DS3231M | I2C1 | 0x68 |
| FM24C64B | Mega I2C | 0x50 |

The LSM6DSL is on SPI3, not I2C. The ESP32 and Mega talk over UART at 115200 baud through the level translators.

## BOM

[BOM.csv](BOM.csv) has the full part list, LCSC numbers, supplier links, and prices. The total below covers five bare boards and the parts for one assembled board.

| Item | Cost |
|------|------|
| PCB (qty 5, 6-layer, 53.3 x 101.6 mm) | $105.00 |
| Stencil (nano, 380 x 280 mm) | $37.00 |
| Components (one board) | $67.38 |
| **Total** | **$209.38** |

The component subtotal is for one board. Multiply it by five to assemble all five PCBs.

## Production

The board is set up for JLCPCB: 6 layers, 1.6 mm FR4 TG155, ENIG finish, 53.3 x 101.6 mm. Gerbers and drill files are in [kicad/production/Mega2560plus.zip](kicad/production/Mega2560plus.zip). The KiCad source is in [kicad/](kicad/).

## Build and testing

V1 build notes, test results, and media are in [proof/V1/PROOF.md](proof/V1/PROOF.md). V2 results will go in `proof/V2/` when the boards are built.

## Repository structure

| Path | Contents |
|------|----------|
| `BOM.csv` | Bill of materials with LCSC part numbers and prices |
| `blender/` | Blender model and render of the board |
| `cad/` | STEP export and mechanical CAD |
| `firmware/` | PlatformIO source for the ATmega2560 and ESP32-S3 |
| `images/V1/` | V1 renders and schematic exports |
| `images/V2/` | V2 schematic exports |
| `kicad/` | KiCad project, schematics, PCB, and production files |
| `proof/V1/` | V1 build and test evidence |
| `JOURNAL.md` | Build log |

## Known issues

- V1: the FT231XS died during bring-up, so USB never enumerated. V2 uses an FT232RL on the 5V rail, but this has not been tested yet.
- V1: programming the ESP32 needed manual boot mode. V2 adds a second USB-C port wired to the ESP32 native USB, also untested.
- V1: the sensors sat next to the buck converter. V2 moves them, also untested.
- V1: Mega I2C, ESP32 I2C, the LSM6DSL, and the microSD slot were not tested.
- V2: has not been fabricated.

## Credits and inspiration

- Arduino Mega 2560 for the outline, headers, and pinout
- The WS2812B 3D model referenced in the KiCad project

## License

Hardware, including the schematics, PCB layout, CAD, and enclosure, is licensed under CERN-OHL-P-2.0. Firmware is licensed under MIT.

SPDX-License-Identifier: CERN-OHL-P-2.0 (hardware), MIT (firmware)
