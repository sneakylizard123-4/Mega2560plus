---
title: "Mega 2560+ V2"
author: sneak
description: "V2 changes for the Mega 2560+ board"
created_at: "2026-08-03T00:00:00Z"
---

# November 11: usb and esp32 fixes

## What I did

- swapped the usb-uart bridge from the ft231xs to an ft232rl
- replaced the esp32-s3-wroom-1u with an esp32-s3-mini-1u
- added a second usb-c port wired straight to the esp32 native usb
- updated the esd protection and cc resistors for the two ports

## Why

- the ft231xs is a 3.3v part and it died on v1, so usb never enumerated. the ft232rl is a 5v part and fits the 5v usb rail without a separate supply
- the esp32 on v1 had no easy programming path. the mini-1u has native usb on dedicated pins, so the second usb-c port can program it without a header or a button dance
- two ports keeps the mega usb-uart and the esp32 usb separate instead of trying to share one connector

## Screenshots

![usb-uart sheet](images/V2/schematics/02-UsbUart.png)
![esp32 sheet](images/V2/schematics/03-ESP32.png)

**Total time spent: 2 hours**

---

# November 12: 5x5 leds and a board rework

## What I did

- removed the scd41 co2 sensor
- replaced the 8 ws2812b leds with a 5x5 grid of 25
- added 12 single color indicator leds with series resistors
- added decoupling for the led grid
- re-annotated the whole board and rerouted the pcb
- moved the sensors away from the buck converter
- kept the board outline at 53.3 x 101.6 mm

## Why

- the scd41 was the most expensive part on v1 and i never got it tested. the bme680 already does temperature, humidity, pressure and gas, so dropping the scd41 cuts cost and one untested block
- the 5x5 grid gives a real display for status and animations instead of a single row of 8
- the indicator leds cover the mega led on d13, the esp32 user and sd leds, the ft232 cbus pins, and the 3.3v, 5v and vin rails. that makes it possible to see what is alive without a serial console
- the sensors sat right next to the buck on v1. moving them apart should keep the temperature and gas readings cleaner
- keeping the outline means the mega headers and shields still fit

## Screenshots

![peripherals sheet](images/V2/schematics/07-Peripherals.png)
![sensors sheet](images/V2/schematics/06-Sensors.png)

**Total time spent: 5.5 hours**

---

# December 6: v2 silkscreen and production files

## What I did

- renamed the board to Mega 2560+ V2 on the copper and mask layers
- re-exported the production zip so the fab files match the silkscreen
- updated the blender model and render to match the v2 board

## Why

- the revision should be readable on the bare board, not just in the filename
- the render and production files need to match the board that gets ordered

## Screenshots

![v2 render](blender/purple.png)

**Total time spent: 1 hour**
