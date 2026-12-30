MCCD – morse code communication device:
MCCD is a device that uses an nrf24l01 radio to transmit morse code messages. It uses an ESP32 C3 supermini as its microcontroller, an ssd 1306 oled for the UI, and a 18350 1600mah F16 vapcell battery for the power supply. There is also an option to use the nrf24l01+PA+LNA which has an external antenna for better range.
You write your messages using morse code with 4 buttons(dot, dash, enter, cancel). You can send them with great reliability. You can send up to 90 chars which get broken up into 3 different packets as the nrf24l01 can only send out 32 chars each transmittion. The radio also transmits a char array with the sender information so the friend will know who sent it.
I built this project because our schools banned phones and I wanted a way to communicate with my friends from far away and about a year ago we would use code morse during lessons to talk to each other from across the classroom. The devices uses morse code instead of a regular keyboard because it's cooler and it is a nice way to make sure that the messages that are coming through are actually written by those good friends.

 
 
![onboard antenna image](/picsForREADME/image.png)
![bent external antenna image](/picsForREADME/image-1.png)
![straight external antenna image](/picsForREADME/image-2.png)

![schematic](/picsForREADME/image-3.png)
![pcb design](/picsForREADME/image-4.png)
![pcb design with copper pour](/picsForREADME/image-5.png)


