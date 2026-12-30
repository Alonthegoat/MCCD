
# BACKGROUND:
MCCD – morse code communication device:
MCCD is a device that uses an nrf24l01 radio to transmit morse code messages. It uses an ESP32 C3 supermini as its microcontroller, an ssd 1306 oled for the UI, and a 18350 1600mah F16 vapcell battery for the power supply. There is also an option to use the nrf24l01+PA+LNA which has an external antenna for better range.

# USAGE:
You write your messages using morse code with 4 buttons(dot, dash, enter, cancel). You can send them with great reliability. You can send up to 90 chars which get broken up into 3 different packets as the nrf24l01 can only send out 32 chars each transmittion. The radio also transmits a char array with the sender information so the friend will know who sent it.

# REASON:
I built this project because our schools banned phones and I wanted a way to communicate with my friends from far away and about a year ago we would use code morse during lessons to talk to each other from across the classroom. The devices uses morse code instead of a regular keyboard because it's cooler and it is a nice way to make sure that the messages that are coming through are actually written by those good friends.

 # images:

![onboard antenna image](picsForREADME/image.png)
![bent external antenna image](picsForREADME/image-1.png)
![straight external antenna image](picsForREADME/image-2.png)

![schematic](picsForREADME/image-3.png)
![pcb design](picsForREADME/image-4.png)
![pcb design with copper pour](picsForREADME/image-5.png)

# BOM::

Part,Type,Quantity,Unit price (USD),Line total (USD),Link,Vendor,Funding,Notes,No.,Designator,Footprint,Value,Manufacturer,Supplier Part,Supplier,Add into BOM
BQ25185DLHR,Part,1,1.6829,8.4145,https://jlcpcb.com/partdetail/C19725033,LCSC,Grant,MPN: BQ25185DLHR,1,BQ,WSON-10_L2.2-W2.0-P0.40-BL-EP_TI_DLH0010A,,TI(????),C19725033,LCSC,yes
1uF,Part,2,0.0087,0.0435,https://jlcpcb.com/partdetail/C15849,LCSC,Grant,MPN: CL10A105KB8NNNC,2,"C1,C3",C0603,1uF,SAMSUNG(??),C15849,LCSC,yes
10uF,Part,2,0.0131,0.0655,https://jlcpcb.com/partdetail/C19702,LCSC,Grant,MPN: CL10A106KP8NNNC,3,"C2,CoutLM",C0603,10uF,SAMSUNG(??),C19702,LCSC,yes
4.7uF,Part,1,0.0137,0.0685,https://jlcpcb.com/partdetail/C19666,LCSC,Grant,MPN: CL10A475KO8NNNC,4,C4,C0603,4.7uF,SAMSUNG(??),C19666,LCSC,yes
100uF,Part,1,0.0875,0.4375,https://jlcpcb.com/partdetail/C15008,LCSC,Grant,MPN: CL31A107MQHNNNE,5,C5,C1206,100uF,SAMSUNG(??),C15008,LCSC,yes
100nF,Part,1,0.0024,0.012,https://jlcpcb.com/partdetail/C1525,LCSC,Grant,MPN: CL05B104KO5NNNC,6,C6,C0402,100nF,SAMSUNG(??),C1525,LCSC,yes
cancel,Part,1,0.0241,0.1205,https://jlcpcb.com/partdetail/C42416252,LCSC,Grant,MPN: SH-6X6X4.5H-TP,7,cancel,SW-SMD_SH-6X6X4.5H-TP,,SHOU HAN(??),C42416252,LCSC,yes
dash,Part,1,0.0241,0.1205,https://jlcpcb.com/partdetail/C42416252,LCSC,Grant,MPN: SH-6X6X4.5H-TP,8,dash,SW-SMD_SH-6X6X4.5H-TP,,SHOU HAN(??),C42416252,LCSC,yes
dot,Part,1,0.0241,0.1205,https://jlcpcb.com/partdetail/C42416252,LCSC,Grant,MPN: SH-6X6X4.5H-TP,9,dot,SW-SMD_SH-6X6X4.5H-TP,,SHOU HAN(??),C42416252,LCSC,yes
LM3671MFX-3.3/NOPB,Part,1,0.982,4.91,https://jlcpcb.com/partdetail/C477918,LCSC,Grant,MPN: LM3671MFX-3.3/NOPB,10,LM,SOT-23-5_L3.0-W1.7-P0.95-LS2.8-BL,,TI(????),C477918,LCSC,yes
ok,Part,1,0.0241,0.1205,https://jlcpcb.com/partdetail/C42416252,LCSC,Grant,MPN: SH-6X6X4.5H-TP,11,ok,SW-SMD_SH-6X6X4.5H-TP,,SHOU HAN(??),C42416252,LCSC,yes
AO3401A,Part,2,0.0791,0.3955,https://jlcpcb.com/partdetail/C15127,LCSC,Grant,MPN: AO3401A,12,"Q1,Q2",SOT-23_L2.9-W1.3-P1.90-LS2.4-BR,,AOS,C15127,LCSC,yes
10k?,Part,2,0.0009,0.0045,https://jlcpcb.com/partdetail/C25744,LCSC,Grant,MPN: 0402WGF1002TCE,13,"R1,R4",R0402,10k?,UNI-ROYAL(??),C25744,LCSC,yes
18k?,Part,1,0.0016,0.008,https://jlcpcb.com/partdetail/C25810,LCSC,Grant,MPN: 0603WAF1802T5E,14,R2,R0603,18k?,UNI-ROYAL(??),C25810,LCSC,yes
560?,Part,1,0.0032,0.016,https://jlcpcb.com/partdetail/C23204,LCSC,Grant,MPN: 0603WAF5600T5E,15,R3,R0603,560?,UNI-ROYAL(??),C23204,LCSC,yes
1k?,Part,1,0.0015,0.0075,https://jlcpcb.com/partdetail/C21190,LCSC,Grant,MPN: 0603WAF1001T5E,16,R5,R0603,1k?,UNI-ROYAL(??),C21190,LCSC,yes
2.2uH,Part,1,0.0692,0.346,https://jlcpcb.com/partdetail/C3007717,LCSC,Grant,MPN: SNR.5030.TYD2R2NT00,17,U4,IND-SMD_L5.0-W5.0_SNR,2.2uH,SOREDE(???),C3007717,LCSC,yes
batteries 4pcs,Part,1,21.75,21.75,https://he.aliexpress.com/item/1005006643253377.html?spm=a2g0o.cart.0.0.295f38daznO5Il&mp=1&pdp_npi=6%40dis%21USD%21USD+27.19%21USD+21.75%21%21USD+21.75%21%21%21%400b14ce1917986655710708797e0dee%2112000037906568580%21ct%21IL%216153590012%21%211%210%21&gatewayAdapt=glo2isr,,Grant,,,,,,VapeWpzz Store,,,
18350 holder,Part,5,0.66,3.30,https://he.aliexpress.com/item/1005008583905704.html?spm=a2g0o.cart.0.0.295f38daznO5Il&mp=1&pdp_npi=6%40dis%21USD%21USD+0.80%21USD+0.66%21%21USD+0.66%21%21%21%400b14ce1917986655710708797e0dee%2112000045832304398%21ct%21IL%216153590012%21%215%210%21&gatewayAdapt=glo2isr,,Grant,,"",BAT1,,,YuLong Store,,Aliexpress,""
NRF24L01+PA+LNA,Part,3,2.45,4.90,https://he.aliexpress.com/item/1005008646429527.html?spm=a2g0o.order_list.order_list_main.5.27d01802las8pf&tblci=GiDDKmmMyF8nVqnS3jRON26f43gdyvoVnTZZ5Ebry2A0AiDA9m4ontiR8_3YupC3ATCaqEE&gatewayAdapt=glo2isr,,Already own,,,,,,,,AliExpress,
NRF24L01,Part,2,1.31,2.62,https://www.aliexpress.com/item/1005005682218502.html?spm=a2g0o.order_list.order_list_main.60.54ff1802oVc7VY,,Already own,,,,,,,,AliExpress,
OLED SSD1306 Blue 2pcs,Part,1,3.78,3.78,https://he.aliexpress.com/item/1005006141235306.html?spm=a2g0o.order_list.order_list_main.25.54ff1802oVc7VY&gatewayAdapt=glo2isr,,Already own,,,,,,,,AliExpress,
OLED SSD1306 Yellow Blue 1pc,Part,1,2.28,2.28,https://he.aliexpress.com/item/1005006141235306.html?spm=a2g0o.order_list.order_list_main.25.54ff1802oVc7VY&gatewayAdapt=glo2isr,,Already own,,,,,,,,AliExpress,
ESP32-C3 Super Mini,Part,3,1.89,5.67,https://he.aliexpress.com/item/1005007546241204.html?spm=a2g0o.order_list.order_list_main.50.54ff1802oVc7VY&gatewayAdapt=glo2isr,,Already own,,,,,,,,AliExpress,
MCCD_GERBER_Y4 PCB,PCB,5,0.40,2.00,https://jlcpcb.com/,,Grant,,,,,,,,,
AliExpress shipping,Shipping,1,3.79,3.79,,,Grant,,,,,,,,,
JLCPCB shipping,Shipping,1,25.93,25.93,,,Grant,,,,,,,,,
extended feeder loading (JLCPCB),Part,4,3.07,12.28,Https://jlcpcb.com/help/article/pcb-assembly-price,JLCPCB,Grant,4 unique extended parts: C19725033; C42416252; C3007717; C477918 (C42416252 shared by 4 switches),,,,,,,,
Total,,,,103.511,,,,,,,,,,,,
Grant total,,,,84.261,,,,,,,,,,,,
