
<div align="center">
  <img src="images/doc/RCKW1 banner.png" width="100%">
  <h1>RCKW1</h1>
  <h4>A rechargeable 7-segment digital watch powered by an ATmega4808 microcontroller featuring an accelerometer, temperature/humidity sensor and more</h4>
  
![EasyEDA](https://img.shields.io/badge/EasyEDA-Pro-1E90FF?logo=easyeda&logoColor=white) ![Arduino](https://img.shields.io/badge/Arduino-MegaCoreX-00979D?logo=arduino&logoColor=white) 



</div>

## The Why?
I really love watches and for a while, I wanted to make my own watch. Though I'm more of an analog person, that would be rather complicated to make on my own don't you think? I came across the Metro 2033 watch while doomscrolling on Pinterest and it inspired me to try and create the watch.

## Key Features
- Four green 7-segment LED digits
- A light sensor that dims the display when needed
- A temperature/humidity sensor
- Magnetic pogo charging
- A custom dock that can charge and program the watch over one USB-C cable
- A wrist-raise wake feature, by the accelerometer, that turns the display on
- Extra features such as a flashlight and a vibration motor for alerts

## Hardware

### Watch
The watch features a 4-layer, 1.0mm board.
<img src="images/doc/Watch Schematic.png">

### PCB
<table>
<tr>
<td><img src="images/pcb/watch/Watch top layer.png"><br><b>Top</b> (signal)</td>
<td><img src="images/pcb/watch/Watch gnd layer.png"><br><b>Inner 1</b> (GND)</td>
</tr>
<tr>
<td><img src="images/pcb/watch/Watch power layer.png"><br><b>Inner 2</b> (power)</td>
<td><img src="images/pcb/watch/Watch bottom layer.png"><br><b>Bottom</b> (signal)</td>
</tr>
</table>

### Dock
The dock features a 2-layer, 1.6mm board.
<img src="images/doc/Dock Schematic.png">

### PCB
<table>
<tr>
<td><img src="images/pcb/dock/Dock top layer.png"><br><b>Top</b> (signal/GND)</td>
<td><img src="images/pcb/dock/Dock bottom layer.png"><br><b>Bottom</b> (signal/GND)</td>
</tr>
</table>

## 3D Models and Enclosures
Only the dock's case has been finished so far. On the base, there's a coin pocket to add some weight when the watch is connecting to the dock so that the magnetic attraction doesn't cause the dock to lift. 
<table>
<tr>
<td><img src="images/pcb/dock/dock 3d view.png"><br><b>Front View</b> (showing pogo connector)</td>
<td><img src="images/pcb/dock/dock 3d view 1.png"><br><b>Back View</b> (showing USB-C connector)</td>
</tr>
</table>

Finally finished the case for the watch
<table>
<tr>
<td><img src="images/pcb/watch/watch case front.png"><br><b>Front View</b> (showing pogo connector)</td>
<td><img src="images/pcb/watch/watch case back.png"><br><b>Back View</b> (showing USB-C connector)</td>
</tr>
</table>


## Firmware
Version 1 of the firmware is complete. It has not yet been tested on the board. I most definitely plan to add more as I still haven't accounted for the temperature/humidity sensor, the accelerometer, the light sensor and the vibration motor. I mostly just needed something simple to test the digits and the timekeeping aspect of the watch. I included the buttons and the flashlight for testing, because those were fairly simple. For the buttons, pressing button 1 adds an hour and pressing button 2 adds a minute. Pressing both will turn on/off the flashlight. 

## AI Disclosure
Claude was used for the initial README draft (just as a page filler), part selection/verification, schematic debugging/review, PCB verification and layout advice, firmware assistance (crystal setup and basic coding tutorial) and BOM link addition. The schematics, component placement, routing, journal, current README and the dock's 3D design are all my work. 

