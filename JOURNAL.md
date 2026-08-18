---
title: "Mega 2560+"
author: sneak
description: "Upgraded Arduino Mega 2560 with an onboard sensor suite and ESP32-S3 co-processor for WiFi and Bluetooth"
created_at: "2026-08-03T00:00:00Z"
---



# August 3: project start

started the mega 2560+ project. wanted to make a beefed-up arduino mega that can sense the room around it and talk to the network without needing external modules. the idea is a mega you can just drop into projects that already knows the temp, co2, air quality, and motion, and has wifi/bluetooth built in.

main mcu is the atmega2560-16a obviously, since its the same chip the real mega uses and i know the ecosystem. added an esp32-s3 as a co-processor for wifi/bt and sensor reading, it handles the wireless stuff so the mega can focus on user code.

set up the kicad project as hierarchical sheets so each block is manageable - power, mega2560, esp32, sensors, peripherals, headers, translator, usbuart. dumped all the datasheets in and started placing the big parts.
![root schematic](images/schematics/01-Root.png)

**Total time spent: 5 hours**

# August 3: wiring up the mega sheet

focused on the mega2560 sheet. the atmega2560 has a ton of pins and i wanted to get the core right first - decoupling on every power pin, the 16mhz crystal with load caps, reset circuit.

this sheet has the fm24c64c fram and w25q128jvs spi flash hooked up, plus the micro sd slot. grabbed an rtc too (ds3231m) so the board can keep time and date over i2c.

was a long slog of wiring. the pin mapping on the mega is 100 pins and i kept cross-referencing the schematic against the real mega pinout so headers stay drop-in compatible with existing mega shields.
![mega2560 sheet](images/schematics/04-MEGA2560.png)

**Total time spent: 4 hours**

# August 3: sensors and esp32

did the sensors sheet - bme680 for temp/humidity/pressure/air quality, scd41 for actual co2 readings, lsm6dsl imu for motion. all on the same i2c bus with different addresses, which is nice and tidy.

the esp32-s3 sheet took the longest. it talks to the mega over uart, and needs its own flash. had to think through the power - esp32 is 3.3v, mega is 5v, so i added an sn74lvc1t45 level translator for the uart lines so they can actually talk without magic smoke.

also threw in the ws2812b-2020 leds, tiny little addressable leds that will look cool as status indicators.
![esp32 sheet](images/schematics/03-ESP32.png)
![sensors](images/schematics/06-Sensors.png)

**Total time spent: 5 hours**

# August 4: finished schematic, started pcb

schematic is done and passing erc. usbuart sheet with the ft231xs and usb-c connector, esd protection on the data lines. power sheet with the tps62163 buck for the main rail and tlv75733 ldo for 3.3v, barrel jack plus a battery option with the polyfuse and mbr0520 so you cant plug things in backwards and destroy everything.

started the pcb layout. this board is going to be huge - its a mega after all, keeping the same form factor so it drops into mega shields. got all the footprints assigned and started placing the big stuff. the mega pin headers take up most of the board, the fun parts go in the middle.
![usbuart sheet](images/schematics/02-UsbUart.png)
![power](images/schematics/05-Power.png)

**Total time spent: 6 hours**

# August 4: board outline and component placement

drew the board outline first. 100x53mm, same as the original mega so it fits shields. the two rows of mega headers (2x18 and 2x6) run along the long edges, the power and analog headers along the short edges. had to nail down the exact edge-to-edge spacing from the mega reference drawings so shields still line up.

then came placement. the atmega2560 goes in the center - its a 14x14mm tquad and there are 100 pins to escape route, so giving it room is critical. esp32-s3 module goes near the top edge, antenna hanging over the board edge so the rf area stays clear underneath. the sensors (scd41, bme680, lsm6dsl) are clustered on the right side away from the switching regulator - you dont want the buck's inductor noise sitting right next to a co2 sensor. the power section takes up the left quarter of the board: barrel jack, polyfuses, tps62163 with its coilcraft inductor, tlv75733 ldos, and all the input/output caps.
![pcb top-down](images/pcb-top-ortho.png)

**Total time spent: 5 hours**

# August 4: power section layout

the power section was the first thing to route because it has the most constraints. the tps62163 buck converter needs fat copper traces between the input caps, the inductor, and the output caps - if these paths are too long or too thin you get voltage ringing and emi. the inductor is a coilcraft xal5030-222mec and it sits right next to the buck ic with short fat connections on both sides.

the input side has two mbr0520 schottky diodes for reverse polarity protection off the barrel jack, two 500mA polyfuses (f1, f2) for overcurrent, and bulk caps. the tps62163 steps this down to 5v, and then two tlv75733 ldo's take it to 3.3v for the esp32 and the sensors. the whole section has heavy copper fills to handle the current and keep the thermal resistance low.
![pcb angled](images/pcb-top-angle.png)

**Total time spent: 4 hours**

# August 5: esp32 placement and antenna keepout

the esp32-s3-wroom-1u has an onboard antenna and this was the scariest part of the layout. you have to keep a keepout zone completely free of copper, ground planes, traces, and silkscreen underneath and around the antenna or you detune it and destroy the rf performance. this means no ground pour on any layer in that zone, no vias, nothing.

positioned the module near the top edge of the board with the antenna overhanging slightly so its clear of everything. the flash chip (w25q128) and its decoupling cap sit on the opposite side of the module away from the antenna. the esp32's 3.3v rail has its own decoupling cluster right at the power pins. routed the uart lines from the esp32 down through the sn74lvc1t45 level translators to the mega's serial1 pins.
![pcb isometric](images/pcb-iso-right.png)

**Total time spent: 3 hours**

# August 5: signal routing and i2c bus

the i2c bus connects the mega, esp32, bme680, scd41, lsm6dsl, ds3231m, and fm24c64c - seven devices all sharing sda and scl with pull-ups. routed this as a differential-ish pair through the middle of the board, keeping it away from the switching regulator's inductor and the esp32's rf area. the bus runs at 400khz so trace length matching isnt critical but keeping it clean is.

the level translators (u16, u17 sn74lvc1t45) sit between the 5v mega side and the 3.3v esp32 side of the uart lines. routed these with short direct paths. the ws2812b leds are daisy-chained on a single data line from the esp32's gpio, running along the bottom edge of the board in a row of eight. each has its own decoupling cap right at the vdd pin.
![pcb bottom](images/pcb-back-angle.png)

**Total time spent: 4 hours**

# August 5: mega pin header escapes and drc

the hardest routing job was escaping all 100 pins of the atmega2560 out to the header pads. the mega's tquad-100 has pins on all four sides, and they have to fan out to two rows of headers along the board edges without crossing each other. this took forever - lots of pushing and shoving traces around to find paths.

used a 6-layer stackup (signal-ground-power-ground-signal-signal) so there are plenty of ground planes and routing channels. the inner power layer handles the 5v and 3.3v distribution. after finishing the routing, ran drc and it passed first try which absolutely shocked me - usually there are at least a few clearance violations or unconnected nets to fix. checked the connectivity report against the netlist to make sure nothing was missed.

tracked down proper step models for the scd41 co2 sensor and the ws2812b leds so the 3d view isnt just a pile of boxes. the scd41 one came straight from sensirion, the ws2812b i grabbed from somewhere sketchy but it looks right. the board is done and it looks clean.
![pcb render](images/pcb-render-top.png)

**Total time spent: 6 hours**

# August 6: spinning render

exported a spinning render of the board to see it from all angles. satisfying seeing the whole thing come together. next up is bom export and picking lcsc parts, and probably some easter eggs on the silkscreen.
![3d render](images/3d-render.png)

**Total time spent: 1 hour**

# August 6: images and firmware

exported the renders of every schematic sheet so the project actually documents itself - root, usbuart, esp32, mega2560, power, sensors, peripherals, translator, headers. renamed the pcb layout render to pcb-render-top so it matches how the 3d render is named, and cleaned up the silkscreen so labels stop overlapping and the board doesnt look like a mess of text. the silkscreen is finally something i want to show people.

also set up the firmware as a platformio project with two environments. the mega runs stock arduino - it drives the usb-uart through the ft231xs, does a read/write sanity check on the fm24c64c fram over i2c, and bridges its serial to the esp32 so the two chips can actually talk. the esp32-s3 polls all the sensors - scd41 co2, bme680, lsm6dsl over spi, ds3231 rtc - checks the w25q128 flash jedec id, and drives the ws2812b leds as a little rainbow status light. wrote the readme to tie the whole thing together.
![schematic index](images/schematics/07-Peripherals.png)
![schematic index](images/schematics/08-Translator.png)

**Total time spent: 3 hours**

# August 8: production files

used the fabrication toolkit to export the production package - gerbers zipped up for jlcpcb, plus a machine-readable bom, a position file for the pick and place, and the ipc netlist for the flying probe test. this board is going to be real soon.
![pcb render](images/pcb-render-iso.png)

**Total time spent: 2 hours**

# August 8: bom and picking lcsc parts

time to figure out what the board actually costs. started the bom export and went part hunting on lcsc. reused a bunch of part numbers from my older boards - the ftdiboard and mp3player boms came in clutch, so all the usb-c, microsd, and sensor parts were already verified. searched out the rest, and had to swap two things that arent stocked anymore: the w25q128jvs flash became the jvsiq variant (same chip, same footprint) and the fm24c64c fram became the fm24c64b since the c never showed up on lcsc.

the smd parts land around $51 per board before shipping. the through-hole mega headers, battery holder, and a couple of the rarer led colors have to be sourced separately. next up is actually pulling the trigger on jlcpcb - pcb is $105 and stencil is $37, so the whole first run shakes out to roughly $200-210 for five boards.
![pcb render](images/pcb-render-bottom.png)

**Total time spent: 4 hours**
