# DIY Nixie Tube Clock (6x IN-16, 2x INS1)

Model: DG-Nixie16 | Nixie Clock (Hardware v2, Enclosure v2, Firmware v1.1) – a custom-designed 6-digit Nixie tube clock built from the ground up in a limited batch of 5 units, featuring a custom PCB, a 3D-printed enclosure designed in FreeCAD, and custom firmware.

## Features

- 6x IN-16 Soviet Nixie tubes (HH:MM:SS display)
- 2x INS-1 neon indicator lamps used as separators between hours, minutes and seconds
- Direct drive using 60x MPSA42 high-voltage NPN transistors (no multiplexing and no reliance on questionable old or fake driver ICs like in my first attempt)
- High-precision timekeeping with a DS3231 RTC module and CR2032 backup battery
- Anti-cathode-poisoning routines: automatic slot-machine digit cycling plus a daily 03:00 AM full-digit cleaning cycle
- Custom enclosure designed in FreeCAD for 3D printing
- 12V to 170V–180V DC boost converter with a 0.1A fast-blow fuse on the 180V DC side

## Hardware & BOM

- 1x Arduino Mega 2560 Pro
- 6x IN-16 Nixie tubes
- 2x INS-1 neon indicator lamps (colon separators)
- 60x MPSA42 transistors (direct high-voltage switching)
- 60x 10k Ohm carbon resistors (0207, 0.25W)
- 6x 22k Ohm resistors (0207)
- 2x 330k Ohm resistors (0411)
- 1x 12V to 170V–180V DC boost converter
- 1x 0.1A fast-blow fuse (180V DC side)
- 1x MP1584EN buck converter module (12V DC to 5V DC, 3A)
- 1x DS3231 RTC module
- 1x CR2032 3V coin cell battery (RTC backup)
- 1x Custom 3D-printed enclosure (approx. 0.5kg PLA filament 0,3kg)
- 14x Hex socket screws (bottom plate)
- 2x 12mm pushbuttons (NO, normally open)
- M3x5mm heat-set inserts (pack of 100)
- 1x 12V DC power supply (approx. 5.2mm barrel connector) and 1x PCB-mount DC barrel jack

Estimated total cost: around 190–250€ per unit depending on tube sourcing, PCB batch size, and shipping.

### !!! Warning: Nixie tubes run on high voltage (around 170V–180V DC). Disconnect power and wait at least 3 minutes before opening the case or working on the circuit. Private DIY project; build and use at your own risk. !!! ###

## Usage & Controls

On the back of the enclosure, there are two pushbuttons: Button 1 is marked with a single dot, and Button 2 with two dots.

- Button 1 (Select & Confirm): Enters setting mode. Pressing it again confirms the current digit and moves to the next one. Pressing it after the last digit (tens of hours) saves the time.
- Button 2 (Change Value): Increments the selected digit by 1 per press.
- Active digit indicator: The digit currently being adjusted blinks at 1 Hz.
- Automatic tube care: The slot-machine effect runs periodically for a few seconds to prevent cathode poisoning, and a deeper cleaning routine illuminates all digits across all tubes for several seconds every day at 03:00 AM.

## Maintenance & Care

- Never use water to clean the enclosure, especially while powered on. Dust the case with a dry, soft cloth, and clean tubes only when powered off and cooled down using a lightly dampened cloth.
- To replace the CR2032 battery on the DS3231 RTC: unplug the power supply, wait at least 5 minutes for capacitors to discharge, remove the 14 hex screws on the bottom plate, swap the cell carefully, align the support cylinders and cables without pinching them, and refasten the 14 screws.

## Repository Structure

```text
├── cad/        # FreeCAD files (.FCStd) and 3D print files (.stl, .step)
├── hardware/   # Schematics, PCB layout, and Gerber files
├── firmware/   # Arduino code (C++)
├── manual/     # Manual PDF (German only)
└── images/     # Build photos and CAD renders
```

## Getting Started

### Hardware & Enclosure

1. Order or make the PCB from the Gerber files in /hardware.
2. Print the case parts from /cad.
3. Solder the low-voltage parts first, check the 5V and 170V–180V outputs, and test before adding the Nixie tubes.

Replicating this build is at your own risk. My own unit has been running continuously since completion without issues and without noticeable heat buildup.

### Firmware

1. Open the code in /firmware using the Arduino IDE.
2. Install the required libraries (for example RTClib).
3. Select Arduino Mega 2560 and upload the code.

## Contact

Created by Amin Hesso
Email: aminhesso.projects@gmail.com
