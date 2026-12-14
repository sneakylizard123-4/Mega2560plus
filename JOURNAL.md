---
title: "Mega 2560+"
author: sneak
description: "Upgraded Arduino Mega 2560 with an onboard sensor suite and ESP32-S3 co-processor for WiFi and Bluetooth"
created_at: "2026-08-03T00:00:00Z"
---

# November 11: starting v2

## What I did:

- went back through the v1 proof and test table
- swapped the usb-uart bridge from the ft231xs to an ft232rl
- replaced the esp32-s3-wroom-1u with an esp32-s3-mini-1u
- added a second usb-c port wired straight to the esp32 native usb
- updated the esd protection and cc resistors for the two ports

## Why:

- the ft231xs is a 3.3v part and it died on v1, so usb never enumerated. the ft232rl is a 5v part and fits the 5v usb rail without a separate supply
- the esp32 on v1 had no easy programming path. the mini-1u has native usb on dedicated pins, so the second usb-c port can program it without a header or a button dance
- two ports keeps the mega usb-uart and the esp32 usb separate instead of trying to share one connector

## Screenshots:

![usb-uart sheet](images/V2/schematics/02-UsbUart.png)
![esp32 sheet](images/V2/schematics/03-ESP32.png)

**Total time spent: 2 hours**

---

# November 12: 5x5 leds and a board rework

## What I did:

- removed the scd41 co2 sensor
- replaced the 8 ws2812b leds with a 5x5 grid of 25
- added 12 single color indicator leds with series resistors
- added decoupling for the led grid
- re-annotated the whole board and rerouted the pcb
- moved the sensors away from the buck converter
- kept the board outline at 53.3 x 101.6 mm

## Why:

- the scd41 was the most expensive part on v1 and i never got it tested. the bme680 already does temperature, humidity, pressure and gas, so dropping the scd41 cuts cost and one untested block
- the 5x5 grid gives a real display for status and animations instead of a single row of 8
- the indicator leds cover the mega led on d13, the esp32 user and sd leds, the ft232 cbus pins, and the 3.3v, 5v and vin rails. that makes it possible to see what is alive without a serial console
- the sensors sat right next to the buck on v1. moving them apart should keep the temperature and gas readings cleaner
- keeping the outline means the mega headers and shields still fit

## Screenshots:

![peripherals sheet](images/V2/schematics/07-Peripherals.png)
![sensors sheet](images/V2/schematics/06-Sensors.png)

**Total time spent: 5.5 hours**

---

# December 6: v2 on the copper

## What I did:

- renamed the board to Mega 2560+ V2 on the copper and mask layers
- re-exported the production zip so the fab files match the silkscreen
- updated the blender model and render
- cleared out the old readme and journal so the v2 docs start clean

## Why:

- the revision should be readable on the bare board, not just in the filename
- if the render and gerbers disagree with the silkscreen it gets confusing fast
- keeping v1 history in proof/v1 and starting the docs over keeps this readable

## Screenshots:

![v2 render](blender/purple.png)

**Total time spent: 1 hour**


# October 10: v1 build and first tests

## What I did:

- soldered the v1 board over october 10-12, starting with the smd parts and then the through hole headers
- fixed a few solder bridges on the main mcu and touch ups after the first pass
- powered the board up and checked the 5v, 3.3v, and 3.3vp rails
- tried the usb-c port, flashed the mega over icsp, and tested the esp32 through the header
- ran quick checks on the neopixels, microsd slot, and mega headers

## Why:

- v1 needed a real build to see what actually worked instead of only what looked fine in kicad
- the rail checks came first so a bad regulator or short would not take more parts out
- the quick bring-up tests showed what was ready and what needed to change for v2

## Screenshots:

![bare board](proof/V1/image/board_arrived.jpg)
![board with parts](proof/V1/image/board_with_parts.jpg)
![first power up](proof/V1/image/board_turns_on.jpg)
![esp32 programming](proof/V1/image/board_esp32_programming.jpg)
![neopixels lit](proof/V1/image/board_neopixels_red.jpg)

**Total time spent: 6 hours**
