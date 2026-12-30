---
title: "MCCD"
github: "https://github.com/Alonthegoat/MCCD.git"
description: "MCCD-morse code communication device. an esp32c3 supemini controls the tiny device which consists of 4 buttons (dot, dash, enter/ok, cancel), an oled screen, a battery and an nrf24l01(for the communications)."
created_at: "2026-12-04"
total_time: "29h 18m"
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

**Total time spent: 4h 48m**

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

**Total time spent: 4h**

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

# December 27, 2026: fixed critical issues in the pcb!
<!-- fabricate:entry 8045 -->

As I was looking at the pcb before going to complete the order, I decided to take a final glance to check for any errors or places where I can optemize it.

I realized that both the LM3671 and the esp32's onboard regulator were connected to the same 3.3V rail. Even though they both output 3.3V, the voltages can be a little different so one could feed current back into the other. Also when running on battery the LM3671 could feed power back through the esp32's unpowered regulator towards the USB, which could damage the USB-to-serial circuit.

I first thought about using a diode to stop the backfeeding but it would drop the voltage and wouldn't completely fix the problem. I decided to use two P-channel MOSFETs connected back to back and controlled by the USB 5V instead. When USB is connected they disconnect the LM3671 from the esp32's 3.3V pin so the esp32 is pwered by its onboard regulator. When USB is disconneted they connect the LM3671 back to the esp32. The two MOSFETs block current in both directions when they are off.

The capacitors were really far from the LM3671 so I moved them closer. The longer connections could add inductance and switching noise, so moving the capacitors closer helps the regulator work properly.

Another issue was that the dash button was connected directly between GPIO21 and ground. GPIO21 is used as UART TX during startup so if the button is pressed while the pin is high it would short to ground. I added a 1k resistor between the button and GPIO21 to limit the current.

I also switched the left and right rows of the esp32-c3 pins because they were on the opposite sides. Now they match the esp32 when I solder it face down.

I am very happy that this project is done and I genuinely think I can learn a lot from it.

![](https://fabricate.hackclub-assets.com/67eca0891cb14fd71d988f86562b8f8a081a89369d3c351cae7f07bbeeab6d0a/image-png/Screenshot%202026-12-27%20154008.png)
![](https://fabricate.hackclub-assets.com/9744570e136042e86b8815373510ebe7f0a4fa036759b28d7621e9a72e352918/image-png/Screenshot%202026-12-27%20153956.png)
![](https://fabricate.hackclub-assets.com/b6036fe3482065931d06d99f334105a7c3a49fc1d34391e479b1966b5b084ed3/image-png/Screenshot%202026-12-27%20153950.png)
![](https://fabricate.hackclub-assets.com/82207f475fe9158c51a639c935450234482b06fa95e3e07bdb168676bd8b0847/image-png/Screenshot%202026-12-27%20153946.png)
![](https://fabricate.hackclub-assets.com/b6cc257d3663fdc6a07dea359d33d441dd189f12bf2341b5b5a863810a9ddb82/image-png/Screenshot%202026-12-27%20153943.png)
![](https://fabricate.hackclub-assets.com/b40cf127994b3ff6d580c131202a37920001201aa9786f2915870fec4bb85518/image-png/Screenshot%202026-12-27%20153940.png)

**Total time spent: 4h**

# December 30, 2026: made the 3d model and ran a sanity check with Tomer
<!-- fabricate:entry 8573 -->

I created the 3D model of the entire pcb WITH all the electronics.

I also asked my friend, Tomer, to take a look at the project and we set together at lunch for about 30 minutes discussing it and, unfortunatly, because he is my only friend that is intersted in this kind of stuff I was only able to run it through him. He thinks that the project is great and that he would totally use it once I order it(because of course I am going to use it with my friends).

At first I was extremly worried that I was going to need to model a screen, a radio and an esp32c3 supermini but turns out grabCAD already all these models, and actually Tomer was the one that showed me this website like a month ago so I am so lucky I remembered his tip. 

Altough I did use to 3d model stuff for my 3d printer, in the last couple of months I didn't find time to 3d model stuff for fun. So I actually enjoyed this part more then I expected, but I did run into some issues, like the sizes being a bit off for the screen and esp32 but that still turned out fine as I just used a different 3d model for the esp32 and the screen was only off by like 2 mm so I decided to keep it. I know they are off because I measuered the parts myself with a digital caliber.

I made 3 models, one for the pcb with the nrf24l01 with the onboard antenna(it says no antenna in the name), one for the pcb with the bent external antenna with the nrf24l01+PA+LNA and one with a straight external antenna. In reality I just made a single fusion 360 project and exported it 3 times with two of the three types of radios hidden each time in order.

![](https://fabricate.hackclub-assets.com/e2d923d07d672cde7187bf53fcae9294c32619b2adea16f6f19313866c9fc498/image-png/Screenshot%202026-12-30%20215925.png)
![](https://fabricate.hackclub-assets.com/cf1dbb82778e35da2cd3857acace5b8d8f744ba3a345ef3d6f501431dfff570c/image-png/Screenshot%202026-12-30%20215917.png)
![](https://fabricate.hackclub-assets.com/310c68ea6448e9fbbc5a426a503bb2b4a77e216cb8a1b0c7985de92d35d29fec/image-png/Screenshot%202026-12-30%20215911.png)
![](https://fabricate.hackclub-assets.com/fccb8f85c18828717bc1f430cebbed8c3fb6bbb60a6cea6545ae292c1a5b3054/image-png/Screenshot%202026-12-30%20215901.png)
![](https://fabricate.hackclub-assets.com/33a243c9d8d87b4478111e3ba409ee0e4507b22a785bb407fce60bf2a196ccdc/image-png/Screenshot%202026-12-30%20215844.png)
![](https://fabricate.hackclub-assets.com/01965fec6595acdba26e25f0589d109365d4623f8096804fc781e351941482f2/image-png/Screenshot%202026-12-30%20215837.png)
![](https://fabricate.hackclub-assets.com/747da874f5839a9a6e27a41e65a57a54bdd81b761ed96885af1a981616380cbc/image-png/Screenshot%202026-12-30%20220050.png)
![](https://fabricate.hackclub-assets.com/7beed1b4d07e431a3fd4814957177cd31a571e6a38fb93924bc94c6ac37a47ec/image-png/Screenshot%202026-12-30%20220032.png)
![](https://fabricate.hackclub-assets.com/429cd2a9ecc0b934e047c61d56ca338b4cb5691377990438e2949098d1169228/image-png/Screenshot%202026-12-30%20220021.png)
![](https://fabricate.hackclub-assets.com/1eccb37257b6b9a097a00d3c80f0e04faa6a047d065895099d4e741ceb9d0508/image-png/Screenshot%202026-12-30%20220006.png)
![](https://fabricate.hackclub-assets.com/08c0d14fb2255d18f1715785541c81765f1846b52ff2a553e9e5a3f845b226a2/image-png/Screenshot%202026-12-30%20215958.png)
![](https://fabricate.hackclub-assets.com/37bdee29f337898a4d125e0a5d7e1552830e065af86d6776eaf74d49d3d00d2b/image-png/Screenshot%202026-12-30%20220147.png)
![](https://fabricate.hackclub-assets.com/d10ef6c1741c184c855f03e8019e8859049c7f09f741c7bc259018854d916952/image-png/Screenshot%202026-12-30%20220140.png)
![](https://fabricate.hackclub-assets.com/3aa0da82db712c210376d5d2442359e1154466135e75712af15319896013e4e9/image-png/Screenshot%202026-12-30%20220130.png)
![](https://fabricate.hackclub-assets.com/ef53e9350c324033a6206fe058e3bc429c22eb58c907b2c59152a1a402a63f66/image-png/Screenshot%202026-12-30%20220117.png)
![](https://fabricate.hackclub-assets.com/1d0d927edb54db47a89f5f191e2977f7a9fb2e8d5a5f5a3eb1da11b00504bc32/image-png/Screenshot%202026-12-30%20220108.png)

**Total time spent: 3h**

# December 30, 2026 (entry 2): created the README, fixed part of the code
<!-- fabricate:entry 8593 -->

I created the readme, uploaded to it the images of the 3d model, schematic, pcb design(with and without copper pour) and BOM.

Honestly this took way more time then it should have. Because this is my first real project with github, I didn't really know what I was doing. At first I used microsoft word to make the readme as I didn't really know another way to edit text(except notepad of course). And then, when I was done writing the readme and uploading images, I needed to upload the BOM table and so at first I just opened the excel from fabricate and tried to copy all of it to the word file(ctrl + a, ctrl + c, ctrl + v), but it would only copy like a 7x7 table to there so I looked up how to do it and while searching for an answer I also tried changing the end of the file from .docx to .md as that is the type of file needed for the readme, and then when I opened it, it opened via VS code so from then on I started working on it from VS code.

Then I looked up a csv to table convertor after looking at other people's projects in the fabricate-ships channel and converted the csv to a table, then copied it to the readme.md and as I was looking at it I excpected it to be like the other tables I saw but it was written in a very wierd way, turns out, while editing a .md file, the table only shows up once you finish editing it and commit the changes. So that took like 20 uneeded minutes to figure that out.

Also after asking a few friends, I came to the conclusion that although the last message feature sounds nice on paper it is pretty useless as the messages are meant to be pretty short and it will just be extra work for little outcome. So maybe in the future if that feature will be needed I will add it but for now it is not needed.

And I also fixed the unmatching pins in the firmware and schematic, I change the pins in the schematic without changing them in the software so I matched them now.

![](https://fabricate.hackclub-assets.com/5355a55a3e0b6646499703eba2007122eaae14746fa17736080c2ab783e1699e/image-png/Screenshot%202026-12-30%20234458.png)
![](https://fabricate.hackclub-assets.com/3caf7dda3e80f3926e1c877bd2bfea82210d82a7dbc97b824fa987a7f2d9d242/image-png/Screenshot%202026-12-30%20234453.png)
![](https://fabricate.hackclub-assets.com/b2e810177dcb78e368e05f4c2264dade768b2263ca48f787c76e0c4858248738/image-png/Screenshot%202026-12-30%20234448.png)
![](https://fabricate.hackclub-assets.com/425a7724faf141806985cb23a744318e1ba93ec2edfcffd6b4458baae0620a97/image-png/Screenshot%202026-12-30%20234443.png)
![](https://fabricate.hackclub-assets.com/c2d50459f96f39290e4bef6fcc4e7b61112c2db2a1bedff50c7e3194c5c86788/image-png/Screenshot%202026-12-30%20234438.png)
![](https://fabricate.hackclub-assets.com/71e03b8dcf6de7aea7c1065336e67432e13cbe654bdd8ebf8b36792e797abc70/image-png/Screenshot%202026-12-30%20234434.png)
![](https://fabricate.hackclub-assets.com/43b68cb31e367fd70e14d40b556a704465152d2879fbf9478fd0dc7ae8a81055/image-png/Screenshot%202026-12-30%20234431.png)

**Total time spent: 2h**

# December 31, 2026: added missing JLCPCB assembly fees to BOM
<!-- fabricate:entry 8601 -->

I added the missing stencil, nitrogen reflow soldering, SMT assembly and jlcpcb assembly set up fees. 

Also I wanted to mention that for most of my github commits, the github copilot automaticly filled the space for the commit and I thought it was normal but onlt now I understand that it might count as AI usage so it is probably important to mention it.

![](https://fabricate.hackclub-assets.com/0c6608ad3587d8856ad59c704b171c0cad09c08f7b71ecd0460313b4fc814b53/image-png/Screenshot%202026-12-31%20004326.png)

**Total time spent: 30m**
