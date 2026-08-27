---
title: "Mega 2560+"
author: sneak
description: "Upgraded Arduino Mega 2560 with an onboard sensor suite and ESP32-S3 co-processor for WiFi and Bluetooth"
created_at: "2026-08-03T00:00:00Z"
---



# August 3: project start

started the mega 2560+ project. the pitch to myself: a beefed-up arduino mega that senses the room and talks to the network without a nest of external modules dangling off it. drop it into any project and it already knows temp, co2, air quality, motion - plus wifi/bt built in.

an honest question worth answering first: why a mega at all in this decade? because the point isn't raw specs, it's the shield ecosystem and the fact that every tutorial ever written targets this pinout. i wanted a board that's a drop-in replacement for a plain mega but doesn't need six dupont wires and a breakout to be interesting.

architecture decision up front: two brains instead of one. main mcu is the atmega2560-16a (same chip as the real thing, keeps shields happy), and an esp32-s3 rides along as co-processor for wifi/bt. splitting it this way means user sketches on the mega keep working even when the wireless side hangs or reboots - ask anyone whose project reboots mid-run because a wifi stack panicked. the esp handles wireless and sensor polling, the mega just runs your code.

set up kicad as hierarchical sheets - power, mega2560, esp32, sensors, peripherals, headers, translator, usbuart - and dumped the datasheets in before drawing anything.
![root schematic](images/schematics/01-Root.png)

**Total time spent: 5 hours**

# August 3: wiring up the mega sheet

the atmega2560 sheet, which is the foundation everything else hangs off. started with the unglamorous core: decoupling on every power pin, 16mhz crystal with properly calculated load caps, reset circuit with pullup.

storage went on this sheet too, and i had to choose: fram (fm24c64c) plus spi flash (w25q128jvs) sounds redundant until you think about what each is for. flash holds big rarely-changing things. fram takes unlimited fast writes - config state, counters, logs - without the wear-out anxiety that makes you paranoid about writing to flash every loop. different jobs, both cheap. added a ds3231m rtc on i2c so the board keeps real time even powered off.

then the long slog: wiring 100 pins while cross-referencing against the real mega's pinout. this is the part where discipline matters more than speed - if one pwm pin ends up swapped, every shield that assumes stock mega mapping breaks silently. constant back-and-forth between my sheet and the reference drawings.
![mega2560 sheet](images/schematics/04-MEGA2560.png)

**Total time spent: 4 hours**

# August 3: sensors and esp32

sensors sheet next. bme680 covers temp/humidity/pressure/voc, lsm6dsl imu does motion, and the scd41 is the interesting pick: it measures actual co2 via photoacoustic sensing rather than guessing from voc levels like the cheap "co2-ish" sensors do. costs more, but a number you can trust beats a number you have to squint at. all three share one i2c bus at distinct addresses - tidy, and none of them need bandwidth.

the esp32-s3 sheet ate the rest of the day. uart link to the mega, own flash, and the voltage problem staring right at me: esp32 is 3.3v, mega is 5v. connecting those directly is how you let the magic smoke out, so sn74lvc1t45 translators go on the uart lines - one per signal since they're single-direction parts, which also forces me to actually declare who talks when. good discipline.

threw in ws2812b-2020 addressable leds for status. tiny 2020 packages, daisy-chained off one gpio, and they make any board instantly look alive.
![esp32 sheet](images/schematics/03-ESP32.png)
![sensors](images/schematics/06-Sensors.png)

**Total time spent: 5 hours**

# August 4: finished schematic, started pcb

schematic complete and passing erc. the remaining sheets fell out of decisions already made: usbuart with ft231xs and usb-c (esd clamps on data lines), power with tps62163 buck for the main rail and tlv75733 ldos for 3.3v. input path got the paranoid treatment: barrel jack plus battery option, polyfuses, mbr0520 schottkys so reversed polarity costs a diode drop instead of the whole board.

picked the tps62163 specifically for efficiency at battery-friendly input voltages - this thing might run portable someday, and every percent of converter loss is runtime.

pcb start. this board is huge because it has to be: same form factor as a real mega so shields fit. footprints assigned, big parts going down. the mega's twin header rows eat most of the board; everything fun goes in the middle.
![usbuart sheet](images/schematics/02-UsbUart.png)
![power](images/schematics/05-Power.png)

**Total time spent: 6 hours**

# August 4: board outline and component placement

outline first: 100x53mm, exact mega dimensions. this is non-negotiable geometry - the two long header rows (2x18 and 2x6) plus power/analog headers on the short edges must match the original within fractions of a millimeter or shields physically won't seat. measured everything off the mega reference drawings twice.

placement logic followed function. atmega2560 dead center - it's a 14x14mm tqfp with 100 pins needing escape routes on all four sides, so starving it of room would make routing miserable. esp32-s3 module near the top edge with the antenna hanging over bare air. sensors (scd41, bme680, lsm6dsl) clustered on the right, deliberately far from where the buck converter would live - no sense putting a switching regulator's inductor next to instruments measuring parts-per-million gas concentrations. power section claimed the left quarter: barrel jack, polyfuses, tps62163 with its coilcraft inductor, ldos, caps.
![pcb top-down](images/pcb-top-ortho.png)

**Total time spent: 5 hours**

# August 4: power section layout

routed power first because it has the hardest constraints and everything else negotiates around it. the tps62163's critical loop - input caps, inductor, output caps - wants to be as short and fat as physically possible. long skinny traces here mean voltage ringing and emi broadcast across the whole board. the xal5030-222mec inductor sits right against the ic, short fat copper on both sides.

full input chain laid out in the order current actually flows: barrel jack, mbr0520 reverse-protection diodes, f1/f2 500mA polyfuses, bulk caps, then the buck making 5v, then two tlv75733 ldos dropping 3.3v for esp32 and sensors. heavy copper fills over the whole section for current handling and thermal spread.

one thing i kept asking myself at every step: where does the return current flow? on a multilayer board the answer should be "directly underneath, in the ground plane", and placement either honors that or fights it.
![pcb angled](images/pcb-top-angle.png)

**Total time spent: 4 hours**

# August 5: esp32 placement and antenna keepout

the scariest rule on this entire board: the esp32-s3-wroom-1u's antenna zone must contain nothing. no copper pour on any layer, no vias, no traces, no silkscreen. detune that antenna and rf performance quietly dies in a way you can't fix with software.

so the module lives near the top edge, antenna slightly overhanging the board into actual free space. w25q128 flash and its decoupling went on the opposite side of the module - metal near the antenna, even a chip, is unwelcome. the esp32's 3.3v decoupling cluster sits tight against its power pins.

routed the uart lines down through the sn74lvc1t45 translators to the mega's serial1 pins. short, direct, done.
![pcb isometric](images/pcb-iso-right.png)

**Total time spent: 3 hours**

# August 5: signal routing and i2c bus

seven devices share one i2c bus: mega, esp32, bme680, scd41, lsm6dsl, ds3231m, fm24c64c. at 400khz nothing here needs length matching - what it needs is hygiene. routed sda/scl as a tidy pair through the middle of the board, well away from the buck inductor and the esp's rf zone, pullups at the bus.

level translators u16/u17 sit exactly where they should: between domains, shortest possible paths. ws2812b data line daisy-chains from an esp32 gpio along the bottom edge, eight leds in a row, each with its own decoupling cap at vdd because these things throw hash back onto supplies when they switch.
![pcb bottom](images/pcb-back-angle.png)

**Total time spent: 4 hours**

# August 5: mega pin header escapes and drc

the boss fight: escaping all 100 pins of the tqfp-100 out to two rows of edge headers without crossings. pins on all four sides fan out to headers running along opposite edges, which means the escape pattern has to stay orderly or it collapses around pin 60 and you start over. lots of nudging traces millimeters at a time.

went 6-layer for this (signal-ground-power-ground-signal-signal): plenty of ground reference under every trace plus a dedicated power layer distributing 5v/3.3v. on two layers this route would've been genuinely painful.

then drc passed on the first try, which honestly shocked me - usually there are clearance violations or a forgotten net lurking somewhere. ran the connectivity report against the netlist anyway to confirm nothing slipped through.

finished with 3d model hunting: proper step files for the scd41 (straight from sensirion) and ws2812b leds so renders aren't boxes pretending to be sensors.
![pcb render](images/pcb-render-top.png)

**Total time spent: 6 hours**

# August 6: spinning render

exported a spinning render to see the board from every angle. there's a specific moment in every hardware project where it stops being nets and pads and becomes A Thing, and this was it. next: bom export, lcsc part numbers, and some easter eggs on the silkscreen.
![3D render](images/3d-render.png)

**Total time spent: 1 hour**

# August 6: images and firmware

exported renders of every schematic sheet - root, usbuart, esp32, mega2560, power, sensors, peripherals, translator, headers - so the repo documents itself instead of requiring a kicad install to read. renamed pcb render to pcb-render-top to match the 3d naming convention. cleaned up silkscreen overlaps until the labels stopped fighting each other; the board finally looks like something i want people to see.

wrote firmware as a platformio project with two environments, matching the two-brain architecture. mega runs stock arduino: drives the ft231xs usb-uart, sanity-checks the fram with a write/read cycle, bridges serial to the esp32 so both chips prove they can talk. esp32-s3 polls every sensor (scd41 co2, bme680, lsm6dsl over spi, ds3231 rtc), checks the w25q128 jedec id, and runs the ws2812bs through a rainbow. nothing fancy - the goal is proof every subsystem is alive.

wrote the readme to tie it together.
![schematic index](images/schematics/07-Peripherals.png)
![schematic index](images/schematics/08-Translator.png)

**Total time spent: 3 hours**

# August 8: production files

fabrication toolkit export: gerbers zipped for jlcpcb, machine-readable bom, pick-and-place positions, ipc netlist for flying probe. everything a fab needs to build this without talking to me. this board is getting real.
![pcb render](images/pcb-render-iso.png)

**Total time spent: 2 hours**

# August 8: bom and picking lcsc parts

time to find out what this actually costs. started from the fabrication toolkit export, then part-hunted on lcsc. big shortcut discovered early: tons of part numbers carried straight over from my older boards - ftdiboard and mp3player boms had verified numbers for all the usb-c, microsd, and sensor parts. past-me did present-me a favor.

had to swap two parts that vanished from stock: w25q128jvs became the jvsiq variant (same die, same footprint, new suffix) and fm24c64c became fm24c64b since the c simply never appears on lcsc. this is the unglamorous half of hardware: your design is only as real as its supply chain.

smtd parts land around $51 per board before shipping. through-hole headers, battery holder, and some rarer led colors get sourced separately. pulling the trigger on jlcpcb soon: $105 pcb, $37 stencil, so roughly $200-210 for five boards all-in.
![pcb render](images/pcb-render-bottom.png)

**Total time spent: 4 hours**
