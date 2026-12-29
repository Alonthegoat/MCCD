---
title: "MCCD"
github: "https://github.com/Alonthegoat/MCCD.git"
description: "MCCD-morse code communication device. an esp32c3 supemini controls the tiny device which consists of 4 buttons (dot, dash, enter/ok, cancel), an oled screen, a battery and an nrf24l01(for the communications)."
created_at: "2026-12-04"
total_time: "31h"
---

# December 5, 2026: built the prototype
<!-- fabricate:entry 4731 -->

I used a breadboard to create two small prototype of the MCCD. Currently it consists of an oled ssd1306 0.91' screen, an nrf24l01 with its voltage regulator and a few capacitors, and of course the esp32c3 supermini. This part was pretty straightforward as I already have experience with these components from prevoius project that I made before knowing about hack club. Next step is the code and then hopefully a pcb!

![](https://fabricate.hackclub-assets.com/e94d5d91b22b73f38a1108f02ad136c620b825127875b4852e78fbccbc20f904/image-jpeg/20261205_094317.jpg)
![](https://fabricate.hackclub-assets.com/6660a005b829cf6e0e1787a007eae781bf915587a8160adfdbd2434910cee946/image-jpeg/20261205_094309.jpg)

**Total time spent: 2h 30m**

# December 10, 2026: got the prototype to work!
<!-- fabricate:entry 5680 -->

I wrote the entire code, unfortunatly I did forget to journal when I was writing it so hopefully I will remember to journal when making the pcb.

The way the deivce works is the following: 
There are 4 buttons, dot, dash, ok/enter, cancel, in this order when counting from closest to the short side of the breadboard. The radio is constantly looking for packets to recieve and, to conserve power, it switches between low, high and maximum power consumption as when the devices are close to each other the radio can recieve packets on low power but when they are far away it needs a lot more power to recive the information. The radio does the same switching when transmitting for the same reason.

When a message is recieved, the screen shows who sent it(as in the future i want to implement a way to choose who to send the message to), and the content of the message itself. You can press any button to leave the recieved message scree.

To send a message, you enter the write message option in the home screen(you can use the dot and dash keys to navigate and then choose with the enter key which option to enter), and you can start writing the message. To write it you use the dot and dash keys to choose a character and you press the ok button to move a character. When you finish writing it, you can hold the ok key for 6 seconds to transmit. After holding the ok for 3 seconds the screen shows "sending???" and after each added second that you press it a qustion mark is taken down. After 6 seconds the screen shows "sending!!!" and when the message was recieved by the other end the screen shows "SENT SUCCESFULLY".

You can also change your name. In the home screen you can choose the change name option and write you new name in the same manner you write messages to send. Although there is a bit of a problem, after you hold the ok when changing a name the screen goes blank until you press a button, but I think im able to fix that.

The code is about 620 lines and because I still dont have a suitable battery setup as this is only a prototype, I used a phone charger to pwer one device and a 9v battery with a voltage regulator to power the second.

The code consists of 4 important functions for the communications(transmit, receive, decodeMorse, buttonPressed), and the rest of the functions, except the loop and the setup, are for the screen(showText, enterWritingScreen, enterChangeNameScreen...).

I did face a wierd problem when writing the code, when the messasge wwas more then like 16 chars it got cut off entierly and there was just random characters after the 16 chars. Turns out the nrf24l01 can only  send out 32kb each time so to fix it I made it so the message and sender information will get sent in 4 different packets.

Now I want to add a way to view the last message you recieved and maybe add a way to choose who you send it too, however that can also be done once the pcb arrives and because I live in israel i was able to complete the code fairly quickly as there is no school on hannuka. Once the holiday ends I will have little to know time to work on the project so I think it is the smartest to work on the code while the pcb will be on the way.

I uploaded the code to the github reposetry.

(Becuase I was using one hand to take the video I was writing slowly, however when you use both hands to write a message you can write surprisingly fast. Almost as fast as writing on a normal phone)

![](https://fabricate.hackclub-assets.com/3c8a1dc0023d0d7546cca9b24e0fc6eabc58eb4aa2f0e5a75e5cafa7291188cd/image-jpeg/113013.jpg)
![](https://fabricate.hackclub-assets.com/d7acdf808204b110958fe78c4e2cb24e9eb207b7dfd981fa84cada990b4a5ffc/image-jpeg/20261208_191900.jpg)
![](https://fabricate.hackclub-assets.com/be5a015dc782e21ab39763b912fae642756e446c1588f71237ad69ab633b06c3/video-mp4/Adobe%20Express%20-%20Adobe%20Express%20-%20Adobe%20Express%20-%20113016%20%281%29.mp4)

**Total time spent: 12h**

# December 11, 2026: made the schematic
<!-- fabricate:entry 5891 -->

I made a starting schematic for the project, it containes a battery charging unit using the esp32c3 supermini usb port, a voltage booster, headers for the screen, headers for the esp32, the 4 buttons, headers for the radio, and a voltage regulator for the radio.

For the battery charging im using the BQ25185 as it charges the battery with a decent amount of current(1A) and is very compact. But, unfotunatly, it does only ouput 4.5v max at its sys pin so I also added the TPS61023 which is a highly effiecient small booster.

I added header pins for the screen, radio and microcontroller. For the esp32, im not going to use the module itself because I already have 5 boards of the esp32c3 supermini with the built in usbc port which I will use for the charging of the battery. I am going to remove the headers pins when making the pcb so i will be able to solder the components onto the board instead of relying on headers. For the screen I will be using the OLED SSD1306 which I have a few of at home. And for the radio i'm gonna use the nrf24l01 although I might switch to a lora Ra-02 as I think it has the same pin layout as the nrf24l01 but I heard it has a much better range and reliabelity. The problem is that the radio uses 3.3v and everything else on the board is 5v so I am using a voltage regulator for it, the LM3671 was the most suitable option in my opinion as it is very efficient and small.

In the past I would use AI or find old youtube videos for using components but this time I acutally read all of the datasheets for the important components that control the chraging and voltage regulations([LM3671](https://www.ti.com/lit/ds/symlink/lm3671.pdf), [TPS61023](https://www.ti.com/lit/ds/symlink/tps61023.pdf) and [BQ25185](https://www.ti.com/lit/ds/symlink/bq25185.pdf?ts=1796915865423&ref_url=https%253A%252F%252Fwww.ti.com%252Fproduct%252Fes-mx%252FBQ25185)). I even made a few lists in a small notebook of the current draw, possible voltage regulators and a to do list(I uploaded a few of the pages but there are more!).

Although I did not chooes a battery yet, I have an 18650 case as a placeholder in the schematic. I will choose a 3.7v rechargable battery but I do not know which model yet.

![](https://fabricate.hackclub-assets.com/089726dfc1d0abef836b26500b841abef0726253f9b6ca65af7e2a579dacfbc6/image-png/Screenshot%202026-12-11%20121737.png)
![](https://fabricate.hackclub-assets.com/0a2cfdb7e9f3d4e72d78fbebb4fb013f28fbfd604ae03f31911beb9fd12edd65/image-png/Screenshot%202026-12-11%20121848.png)
![](https://fabricate.hackclub-assets.com/928bcb123da3a49e50b606a5c10ed30dbb359e2905478568fac9da8043828bd3/image-png/Screenshot%202026-12-11%20121905.png)
![](https://fabricate.hackclub-assets.com/7ecb2fcb560639e9305fceba0f3a5a6f07284384da0aeeb39726b985dda68872/image-jpeg/20261211_121948.jpg)
![](https://fabricate.hackclub-assets.com/bede2fd97521724b19a6f847e95124b94f0495749193c972aad1568d1918d163/image-jpeg/20261211_122001.jpg)
![](https://fabricate.hackclub-assets.com/07463b42fca4a19fe723b7cecf8e37bed856ab338143b1e6d4e8569531332327/image-jpeg/20261211_122017.jpg)
![](https://fabricate.hackclub-assets.com/2bfb7412166c7b8bccdd3902a13ab09fe92d4a8e5dd2f47a7f0b2ce87d0e3e4a/image-png/Screenshot%202026-12-11%20122607.png)
![](https://fabricate.hackclub-assets.com/f5e3350edea23a0c5641de34c9b7355bfe0d134e3e5345b60d80e250c33c117d/image-png/Screenshot%202026-12-11%20122629.png)
![](https://fabricate.hackclub-assets.com/965125cefbc7f3027d3c69fe7ef6f91c356723d3aa82578e52cfcd1cba381cd3/image-png/Screenshot%202026-12-11%20122638.png)

**Total time spent: 8h**

# December 25, 2026: chagned the schemtaic and started the pcb
<!-- fabricate:entry 7767 -->

I worked on the schematic a bit because i relized the circuit can run at 3v3 so there is no need to boot it to 5v volts and regulate it to 3.3 for the nrf24l01.

I noticed a core mistake in the schematic. If the device is not charged, the esp32 is not getting powered by anything. But now that the whole circuit runs on 3.3 volts i can just connect that to the 3v3 pin on the esp32 and it will get its power from there while the 5v pin is still connected to Vin on the charger.

After rereading part of the bq25185 datasheet, I noticed that the reistor in the Ilim pin was set for a bigger battry then I'm planning to use(the 1600mah vapcell 3A which is recomendad to be charged at 500ma instead of what i set earlier to be 1100ma).

I think that these kinds of mistakes are what distingiushes between good pcbs and bad pcbs, so I will try to be more mindful of them in the future.

I also completed laying out the pcb and routed some of it. Because im not sure yet wether im going to use the nrf24l01 with an antenna or without, I added a place to solder one with an antenna and one without. 
At first it might look that it is not possible to solder both the microcontroller and radio without them colliding but because I noticed that the radios are a bit less wide then the distance between the pin rows of the esp32c3 supermini I relized that I can solder the esp32c3 supermini upside down and then solder the radio on top and it should fit almost perfectly between the esp32c3 supermini's pins, and if it doesn't I can always just trim off the pins or angle the ends away from the radio.
I put the battery on the bottom so I won't need to make the pcb bigger.

![](https://fabricate.hackclub-assets.com/a508163b6c2ef35778a2e9ad8d087d73c5d323c95c5544484adc23ec7bd6f06b/image-png/Screenshot%202026-12-25%20163341.png)
![](https://fabricate.hackclub-assets.com/58fd972fddcc5975063ce90e32186d80cd01d280a452246218eb9c068d488550/image-png/Screenshot%202026-12-25%20165235.png)

**Total time spent: 4h**

# December 26, 2026: finished the pcb!
<!-- fabricate:entry 7920 -->

I added the missing connections, a copper pour, changed the way the part of radio in the schematic looks, changed components from extended versions to basic versions and moved the whole battery charging and voltage regulation unit so the screen will be in a better position.

I wanted there to be a way to write with both fingers so I changed part of the layout. I changed the order of the buttons, flipped the screen and moved the battery charging unit and coltage regulation unit to the other side.

Also I relized that becasue I am ordering the pcb from JLCPCB I should probably pay attention to wether the components are basic or extended type because each extended component adds 3.07 dollars to the order and I noticed that almost all of the components in the schematic were extended so I switched them to basic ones so I won't just burn money. I switched almost all of them except for the inductor(U4), the voltage regulator(LM) and charger(BQ). Of course there was no need to switch the headers as they are only placeholders for now and won't be included in the BOM as I will solder onto the created pads the corrosponding components(screen, radio and esp32).

I am planning on using JLCPCB assembly for the smaller components like resistors and capacitors, and soldering the big ones myself(radio, screen esp32 and battery holder).
Now all I need to do is order the battery(vapcell 1600mah) and kingstone 1096P holder from aliexpress, and order the pcb from JLCPCB and hopefully everything will go as planned and the device will work!

![](https://fabricate.hackclub-assets.com/4619e002cd96ca9e7db6b98b9fc0fca09816b417ff322ad3f9fa0df073bf7b41/image-png/Screenshot%202026-12-26%20153811.png)
![](https://fabricate.hackclub-assets.com/32b63cdd9515adeff4b4e793d9e9f66d8c622988af4e5833794f67d0b5bfd017/image-png/Screenshot%202026-12-26%20153836.png)
![](https://fabricate.hackclub-assets.com/747e59d2dce3564379588919645a8e96dbbfedf6312fff6b44cdb7d60c5a61fa/image-png/Screenshot%202026-12-26%20153848.png)
![](https://fabricate.hackclub-assets.com/730f1185dc458df5e1688b6e1527a4117e0899269d86cacbf742b8a010d50885/image-png/Screenshot%202026-12-26%20153903.png)
![](https://fabricate.hackclub-assets.com/3b7160a8b376d0eb6aebc0ba959c7868a4cc038b1f08e7858673463272506b44/image-png/Screenshot%202026-12-26%20153919.png)
![](https://fabricate.hackclub-assets.com/887b802ca53713863cde72ccd4a49895a5980df50df5dab55d63840bbc9eb50e/image-png/Screenshot%202026-12-26%20153927.png)
![](https://fabricate.hackclub-assets.com/908c21a0a2d1b6d5a5654bce7802331d23b6e5121bba803c9497ebed97d9cad1/image-png/Screenshot%202026-12-26%20153953.png)
![](https://fabricate.hackclub-assets.com/e07ee7fa40a8aea7b862b862da18937c50a0accf5ef850aa8dc36203bd635d6d/image-png/Screenshot%202026-12-26%20154006.png)

**Total time spent: 4h 30m**
