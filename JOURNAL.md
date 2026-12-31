---
title: "RCKW1: Digital Watch"
github: "https://github.com/876valeri3/RCKW1"
description: "A 7-segemnt digital display watch with auto dimming, wrist-rise wake, vibration motor and more to come."
created_at: "2026-03-20"
total_time: "44h 12m"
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
![](https://fabricate.hackclub-assets.com/820d51c33263cfe55b861f071df3320b410bfaa36561e1e4c049663abddcec99/image-png/Screenshot%202026-12-20%20170002.png)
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

# December 23, 2026: More (and hopefully final) PCB changes
<!-- fabricate:entry 7534 -->

I felt like I should've done this a long time ago, but I checked the PCB and assembly price on JLCPCB for the watch. I think the assembly was on 5, but the price was still around the same at 2. And......$233.55 without shipping🫠.
> Quote from the 20th
![](https://fabricate.hackclub-assets.com/91a8b677bf93aef67e98797ff8d7f43ac70bffa6009f348ae17c6da6ce71a1cb/image-png/Screenshot%202026-12-20%20180657.png)
Obviously some changes had to be made. I decided the best step is to assemble the bottom only and I do the top. I also didn't realize that putting the soldermask at black for a 4 layer board forced a standard assembly over economic, so unfortunately, I can only get green soldermask. I also removed some extended passive components and changed them to basic. I also removed the pogo ocnnector from assembly since I can hand solder it. Those changes brought the board down to $61.15 without shipping:
![](https://fabricate.hackclub-assets.com/818143656bfc24fe1fef5fc6420dd9a96b031c1f5f33172e7f0487d273d3ce2b/image-png/image.png)
The LIS2DH12TR was standard assembly only, so I changed it to the LIS3DHTR since it was supposedly economic AND standard, but.....it was only standard. So around two hours and redoing the schematics and PCB for the same problem. It's also out of stock too on JLCPCB. On the brighter side, it will be a little easier to assemble myself due to the bigger size and thankfully the passive connections were the same, so schematic change wasn't much of a problem.
> Updated accelerometer schematic
![](https://fabricate.hackclub-assets.com/ad2cbd99adfd99297dc74ea886047af76d716c0b17a439a2a7daceab2bd51652/image-png/image.png)

Onto other stuff, the SHT20 is back in stock, so I decided to change the AHT20 back to the SHT20. A bit more expensive, but falls under economic assembly unlike the AHT20. 
> Updated temperature/humidity sensor schematic
![](https://fabricate.hackclub-assets.com/a4e4186bf302c5b85e2c3f469200d2bca0ef42e0d8beb155d1db47d3b9559811/image-png/image.png)

Since I updated the schematics and the components didn't have the same pinouts, I had to reroute that part of the PCB.
![](https://fabricate.hackclub-assets.com/1f08d039a621c54b349e0b46a05f9eb8b1931ac00e4b6f38d9c07118dacf0ca2/image-png/Screenshot%202026-12-22%20191013.png)
Had a bit of trouble with this capacitor:
![](https://fabricate.hackclub-assets.com/6d30d6f5b09843243fcdefd2c91231717294214c98b7cb9313a7c46e0fa9503b/image-png/Screenshot%202026-12-22%20192518.png)
I couldn't really find anywhere to put the GND via, but with a little magic and reshuffling, I made it work:
![](https://fabricate.hackclub-assets.com/9a0a5c5240a5027f52e9b706cc429ab3251beb2a99806aefd23b0bb4ef544b59/image-png/Screenshot%202026-12-22%20192751.png)
After a bit of struggle moving vias to reasonable areas and finding spaces for GND/+3V3 vias, I managed to reroute the PCB. 
![](https://fabricate.hackclub-assets.com/765d46490a6c190f024f21c5ca1112d33d80d14be81393df0394641579299055/image-png/image.png)

Edit: If I don't get the SHT20 assembled on the PCB, I could get the boards for $46.47. I could get the back assembled minus the sensors and ue a hot plate for those. Then solder the top components. Sounds sensible.
![](https://fabricate.hackclub-assets.com/067f7d2d9df8da950112a3fa476b5bf297f4841bc65a98e8058b3ac21b6e01a6/image-png/image.png)

**Total time spent: 3h**

# December 23, 2026 (entry 2): "FINAL" PCB changes
<!-- fabricate:entry 7547 -->

Rotated the pogo pin connector 180°. The original one didn't have the N-S poles opposite to the watch. Rerouted the board and got zero errors.
> Rerouted board
![](https://fabricate.hackclub-assets.com/471da4c1081ebe89479c4455bac61560f52e1fbadeeb02bc8cedd08bb98315b5/image-png/image.png)
> DRC check
![](https://fabricate.hackclub-assets.com/b2eef7f9b5dfd05dabe0cba90c83e26a16507c0cc3d0b66330b94d504b299c1e/image-png/image.png)

Checked the assembly cost for the PCB and......not bad. Ticked off the pogo connector because I'm gonna solder it myself. I also checked the BOM and saw some passive extended components (R4 and C2), so I changed those to basic parts. 
> Original quote
![](https://fabricate.hackclub-assets.com/0b30132c347a6c404aa3eedd9e9bb367b6e21de546bd52d92991b289e0d75ad1/image-png/Screenshot%202026-12-23%20141849.png)
> Quote after changing the components
![](https://fabricate.hackclub-assets.com/b7fa7c35944a4205da2d027d55d4123857d4102253cccccc3c5922ec305037be/image-png/Screenshot%202026-12-23%20142905.png)
Can you believe that changing two components cause a price decrease of around $7....

**Total time spent: 30m**

# December 24, 2026: Did the 3D model of the dock's enclosure
<!-- fabricate:entry 7722 -->

Imported the PCB into Fusion. Side note, along the way I forgot to take screenshots because I started locking in, but thankfully there's the feature timeline. I kinda design on the go rather than have a specfic thing working with. 
NB It's been a while since I've actually modelled anything, so my modeling might be a bit wonky.
> Dock 3d model
![](https://fabricate.hackclub-assets.com/31a613e1d0a906ad6df92ddd6b83aa5f8a7ffe08f8f9bc8fd1e1a21506239453/image-png/image.png)

I started sketching until something felt right. I added a square pocket for some coins or really anything that's heavy. My reasoning is that when the watch is placed on the dock, the magnetic attraction might cause the watch to lift the dock, so the weight will hold it down.
> 3D case of dock base
![](https://fabricate.hackclub-assets.com/64416e3f410663ba53da999ae0016dbf1376bf36a906f8b4759630f30b0997bc/image-png/image.png)
> 3D case of dock base with pcb
![](https://fabricate.hackclub-assets.com/41eb6e0367b4187cbfce61564e3f2bbdfae73d2a6588beb6fc5ba19891f88af4/image-png/image.png)

Added some rubber feet to prevent movement and sliding.
![](https://fabricate.hackclub-assets.com/b9aba608cd97f7614b124296d43826bdaeee9dadbab6e49cf5e111596e09691a/image-png/image.png)

Onto the cover. Added a cut out for the pogo connector. Sits about 1.85 mm off the case. The slots at the top are mostly for aesthetics than functionality. 
![](https://fabricate.hackclub-assets.com/d8a5f6a833011ebac54cdf4fe605db60bb1f2074a83d2346930ad3a1b445984f/image-png/image.png)
![](https://fabricate.hackclub-assets.com/632a588fd45dc236339283f4a0093ccfdc8403efad027aed421d0285dca90bae/image-png/image.png)

I added a little slot cut out for the PCB's LED. I didn't make it thin because the black filament won't allow light through easily, so cutting it out was easiest. Maybe I might add a clear film or plastic over the slot so it's not fully exposed. 
![](https://fabricate.hackclub-assets.com/f3c86b02006329a42b9361f667691ba1457e8d6fa140e5d838e9438894dbe313/image-png/image.png)

And to the final design for the enclosure
![](https://fabricate.hackclub-assets.com/711639df7e1e978700014891e2e0dbf3eb3f8d72a716cdf03e395901333330b1/image-png/image.png)

![](https://fabricate.hackclub-assets.com/7bd5b0dc5e53d8e25350b3b6b895bfca94a9fc75a19cd9b9e5a990d2fa05f320/image-png/image.png)

The enclosure had some errors and the images above are corrected. 
For one, the model collided with the PCB and I couldn't see it, but a simple section analysis and interference analysis showed it. I did correct it to some degree because my cutout still wasn't enough. As you can see, the capacitor at the front collided with the enclosure, so I had to fix that. 
![](https://fabricate.hackclub-assets.com/a56acb6c5d28be73625100838e797f18b667f4dd6241d75844233fc2fe1f4a80/image-png/Screenshot%202026-12-23%20215711.png)
> Corrected 3d model
![](https://fabricate.hackclub-assets.com/8ece43c1683a0682236e56c9080b9754343c32ae406a69fbc0b0cf935e75132c/image-png/image.png)

Some other issues I fixed:
1. I had the screw holes at Ø2.04.  I actually forgot that holes actually need something to screw into. I eventually changed them to Ø1.72.
2. I had to lengthen the pogo slot because what I originally had didn't account for the flange on the connector.
3. I forgot to chamfer the square coin pocket, so the edges were interfering with the edge of the cover.
4. I had the USB opening height at 6.85 mm, but changed it to 7.5 mm to accomodate thicker plugs.

**Total time spent: 3h**

# December 26, 2026: Starting and completing the firmware
<!-- fabricate:entry 8006 -->

Taking a break from modelling, let's start writing the firmware cause I feel like this will be the hardest part. I'm not usually a fan of coding, because long typing and words can be really annoying, especially if a missing semi-colon can cause the entire code to not compile. But I digress. For the sake of understanding and easy debugging, I used Claude for some tutorials for the code and massive understanding for the crystal timekeeping. 

The ATmega4808 uses MegaCoreX for programming, so I had to add it to Arduino IDE's board manager before I could start.
> GitHub repo for board
![](https://fabricate.hackclub-assets.com/77f6cf0599d2075734edd35576ffa2f9f438ef3e2dfc868ed6332c7725ea5446/image-png/image.png)

After getting the link, I added it to the boards manager and voilà. Board is available for when I'm ready to program. 
![](https://fabricate.hackclub-assets.com/b10147f0f5d8d7322f2e358992eb97b494ea5e3623a1a31921126087661b8145/image-png/Screenshot%202026-12-26%20161427.png)
![](https://fabricate.hackclub-assets.com/1cd1c9ec2bc3b7f22bebb8574ce9f5f03ddf47f11f931fee92726518bf2837ef/image-png/Screenshot%202026-12-26%20161455.png)

For version 1, I didn't want to do anything too crazy. Just something simple and then I build up on it. That would just be the 7-segment display, timekeeping, the buttons and flashlight. Recall, the digits are wired using multiplexing technique. In a nutshell, multiplexing is combining multiple signals into one mainstream signal. And because all the digits share the same signal, you can't set a specific number for digit 1 and another specific number for digit 2 like ARGB LEDs. So, what I had to do was write the code to turn off all the LEDs, set the segment pattern for digit 1 and enable it. After that, it turns off digit 1 and repeats the process for the other digits. The trick is that it's done so fast that they all look lit all at once and you couldn't tell that they were off.
For the numbers, I created a table which tells which LED segment needs to be HIGH or LOW to create the number. Each row represents the number and the 1/0 represents the HIGH/LOW states for the segment of said number. For reference, I used the LED's datasheet to help me "draw out" the numbers.
> 7-segment display datasheet
![](https://fabricate.hackclub-assets.com/e781a4b6f8fad62f34b3cba9102a83d1c25a3b802e382c777d32302af0c85519/image-png/image.png)

And in the end, we get this:
`const byte numbers[10][7] = {
  { 1, 1, 1, 1, 1, 1, 0 },
  { 0, 1, 1, 0, 0, 0, 0 },
  { 1, 1, 0, 1, 1, 0, 1 },
  { 1, 1, 1, 1, 0, 0, 1 },
  { 0, 1, 1, 0, 0, 1, 1 },
  { 1, 0, 1, 1, 0, 1, 1 },
  { 1, 0, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 0, 0, 0, 0 },
  { 1, 1, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 1, 0, 1, 1 },
};
`
> Compiled firmware
![](https://fabricate.hackclub-assets.com/29efd7b37f96fdd967649cd9d37c6ef56a4472bd21142a68cf6c249f8721fa5e/image-png/image.png)

I made a lot of mistakes since my fingers move faster than my brain, but I managed. Most of them were just typos. One was skipping the number 3 for the byte numbers. I was about 2 seconds away from giving up on the crystal's timekeeping aspect of the firmware, but I survived. When I ran compile and it went through, I never felt as much relief before. EVER. For version 2, I want to focus on the sensors and then the vibration motor.

**Total time spent: 3h 30m**

# December 31, 2026: I'm back and did the the watch case
<!-- fabricate:entry 8695 -->

The first one I tried doing was a bit too complicated, especially with my time being so limited now, so I tried again for something simple. I wanted to add a piece specifically to hold the battery and motor. Like an inner frame kind of thing. I also wanted to add a more rugged look. But I was losing time because of other things I had to do, so I just did a redesign to make it much more simple. The first version wasn't saved because I got fed up and closed Fusion. I also plan on keeping this journal short because I have some applications to complete before the end of the day. 
![](https://fabricate.hackclub-assets.com/9ad7ed295c1c01dbce75a0811c15c5278dc70582ebf4fc5b12cfb66a4068d86e/image-png/Screenshot%202026-12-31%20122046.png)
Fusion was the most annoying part of the design. It started behaving disgusting. Software became laggy and some of the commands weren't working even though they should've, like mirror. I decided to take a break and come back, because it was really irritating. When mirror wasn't working, I kept checking why. There were three options for making the mirror: optimized, identical and adjust. For some reason, only optimized worked. 
![](https://fabricate.hackclub-assets.com/32ab2bb5edcbf6072e6e98c1606539a85cdb9cc8302389423666b6ec137a14a0/image-png/image.png)
For the most part, the back of the case should be sturdy enough to hold the components.
![](https://fabricate.hackclub-assets.com/763308033980aa5677812586d92825317244fbf3d283520d97a35e14420c9663/image-png/Screenshot%202026-12-31%20093019.png)
The case is mostly just a simple first prototype. It has the basics for a watch: an outer body, face, back and buttons. I do want to start my original idea again with a dial, inner frame, etc. with a rugged aesthetic to it when I find time and school isn't in the way.
![](https://fabricate.hackclub-assets.com/8a5627aa161750a7d65b54534f9c7c20c2b8949adf7d3a67a3f2b68058bb9461/image-png/image.png)
I'm content with what I have done. Only hoping for the best onward.

**Total time spent: 3h**
