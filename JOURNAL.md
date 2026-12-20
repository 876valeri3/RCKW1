---
title: "RCKW1: Digital Watch"
github: "https://github.com/876valeri3/RCKW1"
description: "A 7-segemnt digital display watch with auto dimming, wrist-rise wake, vibration motor and more to come."
created_at: "2026-03-20"
total_time: "19h 12m"
---

# December 16, 2026: Deciding how the watch works
<!-- fabricate:entry 6634 -->

I love watches, and though the hobby of collecting them has yet to reach me, I still do enjoy owning watches. With that considered, I decided to make my own watch inspired by the Metro 2033 limited edition watch. I liked the used of individual 7 segment displays for clock and though it limits other features such as letters, I do like the simplicity of the watch. 

There isn't alot of information on the watch so I wanted to add some usual features of a digital watch. The watch will include: 
- temperature (maybe humidity) sensing 
- an accelorometer with a wrist-rise wake feature
- a vibration motor for alarms or basic notifications (battery alert, etc.)
- a flashlight at the side and a light dependent resistor for dimming the display. 

I plan on adding more, but those would be more firmware based rather than hardware and what physical components I would need to add.
![](https://fabricate.hackclub-assets.com/75f56b2b26c52a735445432ef1ba8ae91261ac22397db46d324a52741b0271d9/image-jpeg/Untitled%20%281%29.jpg)

**Total time spent: 4h**

# December 17, 2026: Picking components and starting the schematic
<!-- fabricate:entry 6720 -->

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

# December 18, 2026: Finished the schematic!!!
<!-- fabricate:entry 6864 -->

Finally finished the schematic!!!! Took a while with finding the components and then having to find replacements cause some of the components wouldn't work.....sigh. But I am done now. I also realized that I forgot to add the battery sense divider at first, but I added it. 

**Sensors**
- For motion, I used the LIS2DH12 accelerometer. It wakes the watch when I raise my wrist and can detect taps/steps if I so wish to add. 
- For temperature and humidity, I settled on the AHT20. I initially planned on using the SHT40, but it was out of stock on LCSC, so I had to switch. The AHT20 is still capable enough so I won't complain. 
- In the flow chart, I mentioned a LDR, but I realized they are rather bulky and most of them are through-hole. So I decided to use the ALS-PT19 light sensor instead. It's much smaller and does basically the same job.

**Display**
- I really like the colour green so I chose the GS3011CG-G digits. They're 0.30" SMD 7-segment displays in yellow-green.
- I multiplexed all four digits to share 8 segment lines through 8 330Ω and four 2N7002 MOSFETs switch each digit on in turn. The MCU will cycle through them fast enough that they will look lit at once.
- To keep on theme with a clock, I added two green LEDs between the hours and minutes. Makes it easier to read as well.

**Outputs**
- For the vibration motor, I looked at a brushless motor but went back to a brushed coin motor. It's much more simple and handles PWM just fine. 
- I used a 2835 white LED for the flashlight and it's to be switched by an AO3400A.

Here's the finished schematic:

![](https://fabricate.hackclub-assets.com/a2e975fab0f773c152041aa02105db604a9310098d4b5db351daca2ee94d0a2e/image-png/RCKW1%20schematic.png)

Nect up: PCB Layout

**Total time spent: 6h**

# December 19, 2026: Finished component layout for routing
<!-- fabricate:entry 7032 -->

Started PCB layout and finished placing the components. I made the board circular at 40mm and I'm going ot be using 4 layers. Top and bottom layer for signals, an inner GND plane and a second inner layer for 3V3 and VBAT pours plus other signals. Board height will be 1.0mm to keep the watch thin. 


![](https://fabricate.hackclub-assets.com/3585814d183aec64c78c46ed9788f29ac114fab72c0258b22b3eb728f9d2acb3/image-png/image.png)

![](https://fabricate.hackclub-assets.com/4bb5fd84ecd3b0ccc660bc718d0149fcdddc3d770961e3670bdacf06ccf07b88/image-png/image.png)

![](https://fabricate.hackclub-assets.com/68d13abf9e9da3bd8bf65018533410fc9b9756eda74f937eaa3d22d1c08a1594/image-png/image.png)

![](https://fabricate.hackclub-assets.com/46e1718b2f9b15eccbc69f70ff3616041ae5036d50e012ee57694d961ec60808/image-png/image.png)

**Total time spent: 3h 42m**

