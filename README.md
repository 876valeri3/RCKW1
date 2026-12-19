# RCKW1

**A DIY wristwatch inspired by the Metro 2033 watch: four glowing green 7-segment digits, a visibility light, and magnetic charging.**

Built for [Hack Club Fabricate](https://hackclub.com/).

> **Status:** Schematic complete. PCB layout, case and firmware are next.

![RCKW1 block diagram](images/doc/block-diagram-v2.jpeg)

---

## Features

### Metro features
- **Gas mask filter timer:** a countdown mode that warns you with vibration when time runs out
- **Visibility light:** a light sensor lights an indicator (digit 4's decimal point) when you're standing in light

### Everyday features
- Time on 4 green 7-segment digits with a blinking colon, dark until you wake the watch
- **Wrist-raise wake** using an accelerometer
- **Auto brightness** from the light sensor
- **Temperature and humidity** readout
- **Vibration** for alarms and timers
- **Flashlight** with dim and bright modes
- **Magnetic pogo-pin charging dock** with USB-C, so the case has no port hole
- Low-battery warning
- Programmed through the dock (UPDI), so the case stays closed for firmware updates

### Planned (firmware only, no hardware changes)
- Stopwatch
- Tap gestures
- Tube-style boot flicker
- Step counter

---

## Hardware

### Power
| Part | Role |
|---|---|
| SAMZO PR5L4015-3P-C-F | Magnetic pogo connector on the watch (VBUS, GND, UPDI) |
| SMF5.0A | TVS diode: spike and static protection on the charging input |
| B5819W | Schottky diode: reverse-polarity protection |
| MCP73831 | LiPo charger (~100 mA) with charge LED |
| DW01A + FS8205A | Battery protection: overcharge, over-discharge, short circuit |
| RT9080-33GJ5 | 3.3 V LDO, ~2 µA quiescent current |
| 1 MΩ + 1 MΩ divider | Battery voltage sense |
| ~150 mAh LiPo | Battery |

### Microcontroller
| Part | Role |
|---|---|
| ATmega4808 (TQFP-32) | 27 I/O, built-in RTC, programmed over UPDI |
| 32.768 kHz crystal | Keeps time while the MCU sleeps at ~1 µA |

### Sensors
| Part | Role |
|---|---|
| LIS2DH12 | Accelerometer: wrist-raise wake, taps, steps (I2C 0x18) |
| AHT20 | Temperature and humidity (I2C 0x38) |
| ALS-PT19 | SMD light sensor for the visibility light and auto brightness |

### Display and outputs
| Part | Role |
|---|---|
| 4 × GS3011CG-G | 0.30" yellow-green single-digit 7-segment, common cathode, SMD |
| 8 × 330 Ω + 4 × 2N7002 | Segment resistors and digit switches (multiplexing) |
| 2 × green 0603 LEDs | Colon between hours and minutes |
| LCM1027A2445F + AO3400A | Brushed coin vibration motor, with a 1N4148W flyback diode |
| XL-2835UWC-02 + AO3400A | White 2835 flashlight LED, 22 Ω current limit |
| 2 × TS36CA | Side push buttons |

### Charging dock
| Part | Role |
|---|---|
| SAMZO PR5L5015-3P-C-H | Magnetic pogo connector (mates with the watch) |
| USB-C receptacle + 2 × 5.1 kΩ | 5 V input |

The full bill of materials with LCSC part numbers is in [`hardware/BOM`](hardware/).

---

## Schematic

![RCKW1 schematic](images/doc/RCKW1-schematic.png)

---

## Pin map (ATmega4808)

| Pin | Function | Pin | Function |
|---|---|---|---|
| PA0 | Vibration motor | PD0–PD7 | Segments A–G, DP |
| PA1 | Flashlight | PC0–PC3 | Digits 1–4 |
| PA2 / PA3 | I2C SDA / SCL | PF0 / PF1 | 32.768 kHz crystal |
| PA4 | Colon LEDs | PF2 | Accelerometer wake |
| PA6 / PA7 | Buttons | PF3 | Battery sense |
| UPDI | Programming | PF4 / PF5 | Light sensor read / power |

Spare: PA5, PF6.

---

## Design notes

- **Why the ATmega4808?** The design needs about 23 pins. The ATtiny1616 and ATtiny3217 ran out, and the ATmega4808 is in the same family, so it uses the same UPDI programmer and Arduino core (MegaCoreX).
- **Why a regulator?** The accelerometer and temperature sensor are rated to 3.6 V, but a full LiPo sits at 4.2 V.
- **Battery protection:** the cell's minus terminal goes only through the FS8205A MOSFETs. The rest of the watch uses the protected ground.
- **Battery sense:** an always-on 1 MΩ + 1 MΩ divider (~2 µA), so the ADC pin never sees more than 3.3 V.
- **Multiplexing:** all four digits share the 8 segment lines, and the MCU lights one digit at a time, fast enough that they all look lit.
- **Flashlight resistor:** 22 Ω keeps the LED under its 60 mA limit even on a full 4.2 V battery.
- **Part swaps:** the SHT40, TPS7A02, original red digits and through-hole LDR were out of stock or too bulky, so they became the AHT20, RT9080, GS3011CG-G and ALS-PT19.
- **Battery life:** the display and motor run only when you look at the watch or get an alert, so a 150 mAh cell should last months between charges.


## Roadmap

- [x] Feature list and block diagram
- [x] Component selection and BOM
- [x] Schematic: power circuit
- [x] Schematic: MCU
- [x] Schematic: sensors, display, outputs
- [ ] PCB layout (round board)
- [ ] Charging dock PCB
- [ ] Case and strap design
- [ ] Order and assemble
- [ ] Firmware
- [ ] Final photos and video

---

## Tools
- **EasyEDA Pro** (schematic and PCB) with JLCPCB/LCSC parts
- **Fusion 360** (case)
- **Arduino IDE + MegaCoreX** (firmware)

---

## Inspiration
The wristwatch from the *Metro 2033* game. RCKW1 is an original design inspired by its look and features, not a replica.

## License
TBD
