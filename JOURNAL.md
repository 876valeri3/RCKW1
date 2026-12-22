---
title: "RCKW1: Digital Watch"
github: "https://github.com/876valeri3/RCKW1"
description: "A 7-segemnt digital display watch with auto dimming, wrist-rise wake, vibration motor and more to come."
created_at: "2026-03-20"
total_time: "31h 12m"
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

**Total time spent: 5h**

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

**Total time spent: 5h**

# December 19, 2026: Finished component layout for routing
<!-- fabricate:entry 7032 -->

Started PCB layout and finished placing the components. I made the board circular at 40mm and I'm going ot be using 4 layers. Top and bottom layer for signals, an inner GND plane and a second inner layer for 3V3 and VBAT pours plus other signals. Board height will be 1.0mm to keep the watch thin. 


![](https://fabricate.hackclub-assets.com/3585814d183aec64c78c46ed9788f29ac114fab72c0258b22b3eb728f9d2acb3/image-png/image.png)

![](https://fabricate.hackclub-assets.com/4bb5fd84ecd3b0ccc660bc718d0149fcdddc3d770961e3670bdacf06ccf07b88/image-png/image.png)

![](https://fabricate.hackclub-assets.com/68d13abf9e9da3bd8bf65018533410fc9b9756eda74f937eaa3d22d1c08a1594/image-png/image.png)

![](https://fabricate.hackclub-assets.com/46e1718b2f9b15eccbc69f70ff3616041ae5036d50e012ee57694d961ec60808/image-png/image.png)

**Total time spent: 3h 42m**

# December 20, 2026: Changes and errors.....
<!-- fabricate:entry 7158 -->

I finally found some time for myself to completely lock in and finish the electronics side of the project. Before and during routing, I realized I made several mistakes on the schematic. For one, the annotation tool made LED2-LED3 and LED3-LED2. Completely missed it and while wiring, I got really fussy because it wasn't making sense. Then I realized the LEDs got mixed around. Also, I put the filter cap for DW01A on GND instead of VBAT- and I had C3 on the +VBAT side of R14. Sigh:
> Protection error 1
![](https://fabricate.hackclub-assets.com/24aae41dea0a88afe26a28c1601d5811c2e731e065b3a2c000a657921901b9af/image-png/image.png)
> Protection error 2
![](https://fabricate.hackclub-assets.com/4ae92d19bf806c0d5d4df3c692f261d525c459122ea1e2f9a0db9638ea55f6c7/image-png/image.png)


Now to routing......my least favourite part of this all. And of course it decided to be difficult with me. Started on the bottom layer because I knew most of the signals would be on that layer.  
![](https://fabricate.hackclub-assets.com/505b14fc1be797e30a88ba599e9cab6db9ec8def71fa9bd1166e36f2a60dddb7/image-png/Screenshot%202026-12-20%20084832.png)


I had to reconfigure the previous component layout I had, because some of the components weren't at a convenient place for routing, like the crystal and the sensors, so I had to redo those.
> Crystal and capacitors
![](https://fabricate.hackclub-assets.com/39cd0487a54adf23af08832c08068ba2b2b54d70a8071aa7b9d55cd449d18f3c/image-png/Screenshot%202026-12-20%20092010.png)
> Sensors
![](https://fabricate.hackclub-assets.com/06775dfc383a3ea16a31926c35ec57d6595ee46fa986ba52443cee141f40d194/image-png/Screenshot%202026-12-20%20085200.png)

**Total time spent: 4h 30m**

# December 20, 2026 (entry 2): FINISHED ROUTING!!!
<!-- fabricate:entry 7159 -->

After sorting all of that out, I managed to route the rest of the watch. If I recall, I said I'd use 4 layers for the board. The top and bottom layers for signals. I have an inner plane for GND and another for the power planes, namely +VBAT and +3V3. Forgot how fill regions and copper regions worked for a bit and it had me in a tizzy, but I eventually remembered how to do it. 
> Top layer
![](https://fabricate.hackclub-assets.com/2b26a447a81654b79873b715c25f0da1564249c8c0803031037d763733b31d74/image-png/Screenshot%202026-12-20%20132936.png)
> Inner layer 1 (GND)
![](https://fabricate.hackclub-assets.com/7ef8f31a6b13446259b5fa30e648730f2ea95b2c6ea4700fc9d2109b23e8ae18/image-png/Screenshot%202026-12-20%20132906.png)
> Inner layer 2 (Power)
![](https://fabricate.hackclub-assets.com/dab9e8e7fd6ac9aa23a95eac342e1e8d3d48ced92a2ec4f2cffd4737281d2145/image-png/Screenshot%202026-12-20%20132917.png)
> Bottom layer
![](https://fabricate.hackclub-assets.com/3a56308e3af34bf97a48735720ca885bbcbce29d1434294880f46836990c3aa7/image-png/Screenshot%202026-12-20%20132925.png)

And after all of that hassle, I see this on DRC: 
![](https://fabricate.hackclub-assets.com/ac4f4815d8289e0a5f86345df520869d1610b33bb171ed3f44e8e34989e8ac40/image-png/Screenshot%202026-12-20%20133020.png)

Thankfully, it wasn't anything much. I had changed the trace widths for the different nets to make it easy on me, but I changed the max widths and while tracing, some of them went a bit over so I had to correct those. Checked my DRC and got zero. I couldn't be any happier. 
![](https://fabricate.hackclub-assets.com/3c4e139a0038da892b581cc92ca3729ff2a1622decb9fa88456f08a8a24dc37a/image-png/Screenshot%202026-12-20%20133237.png)

**Total time spent: 3h 30m**

# December 20, 2026 (entry 3): Finished the dock's PCB
<!-- fabricate:entry 7160 -->

Onto the dock. I could have just used a simple 3 pin pogo wire as a charger.....but, no. The dock isn't only for charging, but it would be the programming station. I have a USB-C connector connected to a CH340C USB to serial converter, so I'm able to program the watch if it's resting on the dock. It also had ESD protection and the same 3.3V LDO regulator that the watch uses. Routing wasn't half bad, mostly the data lines causing the most problems, but for the most part it was easy.  Here is the finished product:
![](https://fabricate.hackclub-assets.com/7be414449127df14b0e9e22d4012b75f5fd4a46b5f6810521ad21145bd5326cb/image-png/SCH_Schematic2_1-P1_2026-12-20.png)

![](https://fabricate.hackclub-assets.com/29e813567ba73c6c1c65be78386fe89031579f48586d69e3cec37448706ce6de/image-png/Screenshot%202026-12-20%20165341.png)

![](https://fabricate.hackclub-assets.com/109f4b17acef607dba86ed7d4c7dd33ff2467d40a28a64f841b0f50466165f28/image-png/image.png)


While building the dock, I was trying to figure out a way to show that the watch was in a state of charging and realized it made more sense to put that feature on the watch, so I made more amendments to the watch's board and added a voltage divider circuit with Vout connected to my last spare MCU pin to read and show if the watch is being charged. Had to reroute some parts of the board, but it wasn't bad.
> Finished schematic
![](https://fabricate.hackclub-assets.com/2e194064c5823654bdbad91b68054ff2d80b5ee8267485dc0110cd3d50624c41/image-png/SCH_Schematic1_1-P1_2026-12-20.png)


> Top layer
![](https://fabricate.hackclub-assets.com/dfa4ce65c6b8ed9ec7cee4b32864dc0c91bd992796f8c9cccfcd5b272153596d/image-png/image.png)
> Inner layer 1 (GND)
![](https://fabricate.hackclub-assets.com/72570416d9c45f42ee1e2995ce698590d2e30c9bf56b27ae1d45fdbdc24c1536/image-png/image.png)
> Inner layer 2 (Power)
![](https://fabricate.hackclub-assets.com/ad9901f1e80617a1144b77a12b34719ffe4334f93c9385b9f9768157db8b9dff/image-png/image.png)
> Bottom layer
![](https://fabricate.hackclub-assets.com/6d7174a6d41feedc711efb24042a825025625c5010cda0aa63032460992f0ab2/image-png/image.png)


And finally...THE RENDERS. I did not know that EasyEDA now had a ray tracing feature that you could enable, but I must say it looks really good. For some reason, when I tried rendering with a black soldermask, the renders appeared white or had white underneath. And when I tried to render the back layer on the PCB it didn't work. Oh well. But other than those, I think the renders look really good. 
> Dock
![](https://fabricate.hackclub-assets.com/84007d643b0d7909678518642bfc5c4ef4e1edcaac0e3448fe6d9ff49c1be382/image-png/Screenshot%202026-12-20%20171856.png)

![](https://fabricate.hackclub-assets.com/05a3ce9bda0b7793319d5b4a25471bd88b0d2713eb2e697f402eec60d4431971/image-png/Screenshot%202026-12-20%20174029.png)
> Watch
![](https://fabricate.hackclub-assets.com/6ed390ab974c96b03833835bf5fe7185ab6cc9e4a4405dbd1a40be2b6563a5e0/image-png/Screenshot%202026-12-20%20175109.png)




I finally decided which battery size I was gonna use as well. The toss up was between 302530 and 502020. 302530 was thinner, but wider making it hard to find somewhere reasonable to put it on the board. The 502020 is 5mm thick, but much smaller and I eventually settled on it. 
> 302530
![](https://fabricate.hackclub-assets.com/b7d26cd1ad402b549651d5e90f9d62d1191940b80fa7963f7f76513b740f3d8f/image-png/Screenshot%202026-12-20%20201459.png)
> 502020 (settled)
![](https://fabricate.hackclub-assets.com/e5a29bf45d1e052031ed692d2ac467a40e066e927e4ae2714b12d8ca8dae0352/image-png/Screenshot%202026-12-20%20201753.png)

**Total time spent: 4h 30m**

# December 21, 2026: Battery Revision
<!-- fabricate:entry 7332 -->

Previously, I settled on using a 502020 package size for the battery. However, after some pondering, I realized I made an error with measurements for the battery. I had 35mm x 25mm when it should've been 25mm x 20mm when I mentioned the size of the 352025 battery. And doing some comparisons, the 502020 package's thickness far exceeded a range suitable for the pogo connectors. Looking at the PCB-Battery 3D images, you can clearly see that the charging pins do not make contact that much with those on the dock. The distance between the pogo connector and battery is around 0.95mm on the 352025 package and 2.45mm for the 502020 package. What does that mean? Well, the battery's extrusion will hinder the watch's pogo pins from getting any contact from the dock if the dock's pogo pins stick out approximately 1mm.
> Corrected battery dimensions
![](https://fabricate.hackclub-assets.com/f8107c108d64241d5352d315a5181144f95adb2e4f955b19a2a000e7e0656673/image-png/image.png)
> 352025 package
![](https://fabricate.hackclub-assets.com/170ae11a94c915edc681e32636ee7926c13303882d236ef39eff9b323a0ed119/image-png/image.png)
> 502020 package
![](https://fabricate.hackclub-assets.com/287525c692bb6ea3071a1d78a44ae03641160b5bcd6c58c0f2791f4762e6e109/image-png/image.png)
> 352025 on the dock
![](https://fabricate.hackclub-assets.com/558c73c9549a229570d807d90fb80d0befdd64865fca1cf37785403bdec253ba/image-png/image.png)
> 502020 on the dock
![](https://fabricate.hackclub-assets.com/9b65e67cd9de8156fe4c6dd2e76f3190b1e94ec6c337e560e8443d917e2c823c/image-png/image.png)


I'm also contemplating whether or not I should put the dock's pogo connector on the bottom layer. It would allow more room for the battery's thickness and the watch's case. 
> 352025 on the dock
![](https://fabricate.hackclub-assets.com/4529ba65bfc2b54172733431ed05a2af83f18c2331618b16f8424553dc623b38/image-png/image.png)
> 502020 on the dock
![](https://fabricate.hackclub-assets.com/87950d217136810ef9b7810da3a404db82e7dbbc67ae74edac3f36632bd7fcb0/image-png/image.png)

That being said, I'm going back to the 352025 package for the battery.

Errors, learning, fixing.......

**Total time spent: 1h**

**Total time spent: 1h**

