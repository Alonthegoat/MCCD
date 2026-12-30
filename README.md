<img width="1225" height="590" alt="image" src="https://github.com/user-attachments/assets/aef029ff-dfec-4b9e-baf1-800d861542a9" />

##BACKGROUND:
MCCD – morse code communication device:
MCCD is a device that uses an nrf24l01 radio to transmit morse code messages. It uses an ESP32 C3 supermini as its microcontroller, an ssd 1306 oled for the UI, and a 18350 1600mah F16 vapcell battery for the power supply. There is also an option to use the nrf24l01+PA+LNA which has an external antenna for better range.

##USAGE:
You write your messages using morse code with 4 buttons(dot, dash, enter, cancel). You can send them with great reliability. You can send up to 90 chars which get broken up into 3 different packets as the nrf24l01 can only send out 32 chars each transmittion. The radio also transmits a char array with the sender information so the friend will know who sent it.

##REASON:
I built this project because our schools banned phones and I wanted a way to communicate with my friends from far away and about a year ago we would use code morse during lessons to talk to each other from across the classroom. The devices uses morse code instead of a regular keyboard because it's cooler and it is a nice way to make sure that the messages that are coming through are actually written by those good friends.

 ##images:

![onboard antenna image](picsForREADME/image.png)
![bent external antenna image](picsForREADME/image-1.png)
![straight external antenna image](picsForREADME/image-2.png)

![schematic](picsForREADME/image-3.png)
![pcb design](picsForREADME/image-4.png)
![pcb design with copper pour](picsForREADME/image-5.png)

[Full BOM with part numbers and costs](./BOM.csv)

| Item | Reference | Quantity | Unit price (USD) | Funding | Source |
| --- | --- | --- | ---: | --- | --- |
| BQ25185DLHR battery charger | BQ | 1 per board | 1.6829 | Grant | [C19725033](https://jlcpcb.com/partdetail/C19725033) |
| 1 µF capacitor (0603) | C1, C3 | 2 per board | 0.0087 | Grant | [C15849](https://jlcpcb.com/partdetail/C15849) |
| 10 µF capacitor (0603) | C2, CoutLM | 2 per board | 0.0131 | Grant | [C19702](https://jlcpcb.com/partdetail/C19702) |
| 4.7 µF capacitor (0603) | C4 | 1 per board | 0.0137 | Grant | [C19666](https://jlcpcb.com/partdetail/C19666) |
| 100 µF capacitor (1206) | C5 | 1 per board | 0.0875 | Grant | [C15008](https://jlcpcb.com/partdetail/C15008) |
| 100 nF capacitor (0402) | C6 | 1 per board | 0.0024 | Grant | [C1525](https://jlcpcb.com/partdetail/C1525) |
| Cancel button | cancel | 1 per board | 0.0241 | Grant | [C42416252](https://jlcpcb.com/partdetail/C42416252) |
| Dash button | dash | 1 per board | 0.0241 | Grant | [C42416252](https://jlcpcb.com/partdetail/C42416252) |
| Dot button | dot | 1 per board | 0.0241 | Grant | [C42416252](https://jlcpcb.com/partdetail/C42416252) |
| LM3671MFX-3.3/NOPB buck converter | LM | 1 per board | 0.982 | Grant | [C477918](https://jlcpcb.com/partdetail/C477918) |
| OK button | ok | 1 per board | 0.0241 | Grant | [C42416252](https://jlcpcb.com/partdetail/C42416252) |
| AO3401A MOSFET | Q1, Q2 | 2 per board | 0.0791 | Grant | [C15127](https://jlcpcb.com/partdetail/C15127) |
| 10 kΩ resistor (0402) | R1, R4 | 2 per board | 0.0009 | Grant | [C25744](https://jlcpcb.com/partdetail/C25744) |
| 18 kΩ resistor (0603) | R2 | 1 per board | 0.0016 | Grant | [C25810](https://jlcpcb.com/partdetail/C25810) |
| 560 Ω resistor (0603) | R3 | 1 per board | 0.0032 | Grant | [C23204](https://jlcpcb.com/partdetail/C23204) |
| 1 kΩ resistor (0603) | R5 | 1 per board | 0.0015 | Grant | [C21190](https://jlcpcb.com/partdetail/C21190) |
| 2.2 µH inductor | U4 | 1 per board | 0.0692 | Grant | [C3007717](https://jlcpcb.com/partdetail/C3007717) |
| Vapcell F16 18350 batteries (3-pack) | — | 1 pack | 17.58 | Grant | [AliExpress](https://he.aliexpress.com/item/1005006643253377.html) |
| 1096P battery holder | BAT1 | 1 per device | 0.66 | Grant | [AliExpress](https://he.aliexpress.com/item/1005008583905704.html) |
| NRF24L01+PA+LNA radio | — | 3 | 2.45 | Already own | [AliExpress](https://he.aliexpress.com/item/1005008646429527.html) |
| NRF24L01 radio | — | 2 | 1.31 | Already own | [AliExpress](https://www.aliexpress.com/item/1005005682218502.html) |
| SSD1306 OLED, blue (2-pack) | — | 1 pack | 3.78 | Already own | [AliExpress](https://he.aliexpress.com/item/1005006141235306.html) |
| SSD1306 OLED, yellow and blue | — | 1 | 2.28 | Already own | [AliExpress](https://he.aliexpress.com/item/1005006141235306.html) |
| ESP32-C3 Super Mini | — | 3 | 1.89 | Already own | [AliExpress](https://he.aliexpress.com/item/1005007546241204.html) |
| MCCD PCB | — | 5 | 0.40 | Grant | [JLCPCB](https://jlcpcb.com/) |
| AliExpress shipping | — | 1 order | 3.15 | Grant | — |
| JLCPCB shipping | — | 1 order | 25.93 | Grant | — |
| JLCPCB extended feeder loading | — | 4 feeders | 3.07 | Grant | [JLCPCB](https://jlcpcb.com/help/article/pcb-assembly-price) |


