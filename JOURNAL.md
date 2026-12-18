---
title: "RCKW1: Digital Watch"
github: "https://github.com/876valeri3/RCKW1"
description: "A 7-segemnt digital display watch with auto dimming, wrist-rise wake, vibration motor and more to come."
created_at: "2026-03-20"
total_time: "9h 30m"
---

# December 16, 2026: Deciding how the watch works

I love watches, and though the hobby of collecting them has yet to reach me, I still do enjoy owning watches. With that considered, I decided to make my own watch inspired by the Metro 2033 limited edition watch. I liked the used of individual 7 segment displays for clock and though it limits other features such as letters, I do like the simplicity of the watch. 

There isn't alot of information on the watch so I wanted to add some usual features of a digital watch. The watch will include: 
- temperature (maybe humidity) sensing 
- an accelorometer with a wrist-rise wake feature
- a vibration motor for alarms or basic notifications (battery alert, etc.)
- a flashlight at the side and a light dependent resistor for dimming the display. 

I plan on adding more, but those would be more firmware based rather than hardware and what physical components I would need to add.

![](https://fabricate.hackclub-assets.com/75f56b2b26c52a735445432ef1ba8ae91261ac22397db46d324a52741b0271d9/image-jpeg/Untitled%20%281%29.jpg)

**Total time spent: 4h**

# December 17, 2026: Picking components and starting the schematics

Moving on to components selection was actually fun. My preferred PCB design tool for this project will be EasyEDA because I find their JLCPCB integration to be convenient for me.

**Power Circuit**
- Since the watch will be rechargeable, I plan on using magnetic pogo pins. They add that "professional" look that most smartwatches have and the magnets snap the watch onto the dock in the right orientation. 
- The MCP73831 is a reliable and cheap LiPo battery charger hence the selection.
- The RT9080-33GJ5 is 3.3V fixed, 600mA LDO linear voltage regulator with ultra-low quiescent current (about 2 µA) which makes it perfect for the watch. It barely draws from the battery when idle, but provides enough current to keep the watch powered.
- The SMF5.0A protects the charging input from voltage spikes and static and the B5819W protects it if power is ever connected backwards.  
- The FS8205A and DW01A make the battery protection circuit. The DW01A monitors the battery voltage and current and if the battery is overcharged, drained too low or shorted, it turns off one of the FS8205A's two MOSFETs to cut the battery off. Since the battery will technically sit on my wrist, this was a necessity. 

**Microcontroller**
- I initially planned on using the ATtiny 1616, but then I realized I needed more pins (about 22). I then considered the ATtiny3217, but ran into the same problem. I finally settled on the ATmega4808. Thankfully it uses the same UPDI programmer so.....convenience. It also has its own built-in RTC, so I'll add a 32.768 kHz crystal to keep time while the chip sleeps at about 1 µA. 

I've so far completed both schematics: 

![](https://fabricate.hackclub-assets.com/d9a068fa2733f0f81e200d71fa1a50884ad3cc23ae229f6bc711ac50b4f064f0/image-png/image.png)

![](https://fabricate.hackclub-assets.com/7ec6483222bd5310ca308522ca83e23e4d2d85208f6c22cf825d5cbc56aaf584/image-png/image.png)

**Total time spent: 5h 30m**
