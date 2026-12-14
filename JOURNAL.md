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
- replaced the esp32-s3-wroom-1u with an esp32-s3-mini-1u to save space (usb is big)
- added a second usb-c port wired straight to the esp32 native usb
- updated the esd protection and cc resistors for the two ports

## Why:

- ft231xs cant handle 5v and cooked itself
- needed to use uart to flash the esp32 -> slow and janky
- 2 usbs make programming easier

## Screenshots:

![usb-uart sheet](images/V2/schematics/02-UsbUart.png)
![esp32 sheet](images/V2/schematics/03-ESP32.png)

**Total time spent: 2 hours**

---

# November 12: 5x5 leds and a board rework

## What I did:

- removed the scd41
- replaced the 8 ws2812b leds with a 5x5 grid of 25
- added indicator leds
- added decoupling for the led grid
- re-annotated the whole board and rerouted the pcb
- moved the sensors away from the buck converter
- kept the board outline at the standard mega 2560 size

## Why:

- price to performance of the scd41 sucks and it isnt needed most of the time
- 5x5 grid makes room for bigger neopixel projects
- indicator led silkscreen makes sure i know what each led does
- sensors sat right next to buck converter on the v1 -> highly suboptimal for sensor readings
- keeping the mega footprint for maximum compatibility

## Screenshots:

![peripherals sheet](images/V2/schematics/07-Peripherals.png)
![sensors sheet](images/V2/schematics/06-Sensors.png)

**Total time spent: 5.5 hours**

---

# December 6: v2 on the copper

## What I did:

- changed mask and copper text to add v2
- remade gerbers for v2 (again)
- blender model and render
- cleaned readme

## Why:

- to make the v2 board more noticable that it isnt the v1 board
- put v1 proof in proof/V1 to make room for v2

## Screenshots:

![v2 render](blender/purple.png)

**Total time spent: 1 hour**


# October 10: v1 build and first tests

## What I did:

- started building the v1 pcb
- fixed solder bridges on the ft231xs and mega2560
- powered up the board and tested power rails
- tried to program over usb (didnt work)
- programmed over icsp (worked)
- tested the neopixels, card slot and headers

## Why:

- needed to prove my work works
- rail checks to make sure there arent any shorts
- test programming esp32 and mega2560
- tested sensors and neopixels

## Screenshots:

![bare board](proof/V1/image/board_arrived.jpg)
![board with parts](proof/V1/image/board_with_parts.jpg)
![first power up](proof/V1/image/board_turns_on.jpg)
![esp32 programming](proof/V1/image/board_esp32_programming.jpg)
![neopixels lit](proof/V1/image/board_neopixels_red.jpg)

**Total time spent: 6 hours**
