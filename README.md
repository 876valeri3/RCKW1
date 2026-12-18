# RCKW1

**A DIY wristwatch inspired by the Metro 2033 watch: four glowing 7-segment digits, a visibility light, and magnetic charging.**

Built for [Hack Club Fabricate](https://hackclub.com/).

> **Status:** Schematic is in progress (power and MCU done). PCB layout, case and firmware are next.

![RCKW1 block diagram](images/block-diagram.png)

(side note: images are pending)

---

## Features

### Metro features
- **Gas mask filter timer:** a countdown mode that warns you with vibration when time runs out
- **Visibility light:** a light sensor lights an indicator when you're standing in light

### Everyday features
- Time on 4 single-digit 7-segment LEDs, dark until you wake the watch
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
| MCP73831 | LiPo charger (~100 mA) |
| DW01A + FS8205A | Battery protection: overcharge, over-discharge, short circuit |
| RT9080-33GJ5 | 3.3 V LDO, ~2 µA quiescent current |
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
| GL5528 LDR | Light level for the visibility light and auto brightness |

### Display and outputs
| Part | Role |
|---|---|
| 4 × ARKLED SM460281N/7 | 0.28" red single-digit 7-segment, common cathode |
| 4 × 2N7002 | Digit switches (multiplexing) |
| 10 mm coin motor + AO3400A | Vibration |
| White LED + AO3400A | Flashlight |

The full bill of materials with LCSC part numbers is in [`hardware/BOM`](hardware/).

---

## Pin map (ATmega4808)

| Pin | Function | Pin | Function |
|---|---|---|---|
| PA0 | Vibration motor | PD0–PD7 | Segments A–G, DP |
| PA1 | Flashlight | PC0–PC3 | Digits 1–4 |
| PA2 / PA3 | I2C SDA / SCL | PF0 / PF1 | 32.768 kHz crystal |
| PA6 / PA7 | Buttons | PF2 | Accelerometer wake |
| UPDI | Programming | PF3 | Battery sense |
| | | PF4 / PF5 | LDR read / power |

Spare: PA4, PA5, PF6.

---

## Design notes

- **Why the ATmega4808?** The design needs about 22 pins. The ATtiny1616 and ATtiny3217 ran out, and the ATmega4808 is in the same family, so it uses the same UPDI programmer and Arduino core (MegaCoreX).
- **Why a regulator?** The accelerometer and temperature sensor are rated to 3.6 V, but a full LiPo sits at 4.2 V.
- **Battery protection:** the cell's minus terminal goes only through the FS8205A MOSFETs. The rest of the watch uses the protected ground.
- **Battery sense:** an always-on 1 MΩ + 1 MΩ divider (~2 µA), so the ADC pin never sees more than 3.3 V.
- **Battery life:** the display and motor run only when you look at the watch or get an alert, so a 150 mAh cell should last months between charges.

---

## Repo structure

```
RCKW1/
├── hardware/      # EasyEDA schematic, PCB, BOM
├── firmware/      # Arduino (MegaCoreX) code
├── case/          # Fusion 360 / STEP files for the case and dock
├── images/        # Diagrams, renders, photos
└── journal/       # Build log
```

---

## Roadmap

- [x] Feature list and block diagram
- [x] Component selection and BOM
- [x] Schematic: power circuit
- [x] Schematic: MCU
- [ ] Schematic: sensors, display, outputs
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
