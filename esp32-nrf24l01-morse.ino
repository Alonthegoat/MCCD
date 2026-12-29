

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 32 



Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

//SPI::
#define MY_SCK 4
#define MY_MISO 0
#define MY_MOSI 1
#define MY_CSN 3
#define MY_CE 5

//WIRE::
#define MY_SDA 20
#define MY_SCL 21


const char tree[] =
  "??"
  "TE"
  "MNAI"
  "OGKDWRUS"
  "??QZYCXBJP?L?FVH"
  "09?8???7???????61???????2???3?45";

String code = "";

RF24 radio(MY_CE, MY_CSN); //CE CSN

boolean sender = false;
boolean first = false;
boolean second = false;
boolean third = false;

// Unique pipe address used for communication
const byte address[6] = "00001";

#define LED_PIN 8

int dotPin = 10;
int dashPin = 2;
int okPin = 7;
int cancelPin = 6;

boolean dotState;
boolean dashState;
boolean okState;
boolean cancelState;

boolean lastDot = true;
boolean lastDash = true;
boolean lastOk = true;
boolean lastCancel = true;

enum Screen : byte { HOME, WRITING, CHANGE_NAME, RECIEVE, LAST_MESSAGE};
Screen screen = HOME;

String pointingTo = "write";

int collumn = 0;

struct Message {
  char sender[30];
  char text[96];
};

unsigned long int startOk;
unsigned long int startCancel;

boolean holdingOk = false;
boolean holdingCancel = false;

struct Message message = {"alon", ""};

struct Message recievedMessage;

char last_name[20];


void setup() {
  Serial.begin(115200);

  SPI.begin(MY_SCK, MY_MISO, MY_MOSI, MY_CSN);
  Wire.begin(MY_SDA, MY_SCL);

  pinMode(dotPin, INPUT_PULLUP);
  pinMode(dashPin, INPUT_PULLUP);
  pinMode(okPin, INPUT_PULLUP);
  pinMode(cancelPin, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, HIGH);

  if (!radio.begin()) {
    Serial.println(F("radio not detected"));
    while (true){
      Serial.println(F("nRF24L01 not detected"));
    }
  }
  if (!display.begin()) {
    while(1){
      Serial.println(F("screen not working"));
    }
  }
  
  display.setTextColor(WHITE);
  display.setTextSize(1);

  enterHomeScreen(1); 

}



void loop() {

  

  dotState = digitalRead(dotPin);
  dashState = digitalRead(dashPin);
  okState = digitalRead(okPin);
  cancelState = digitalRead(cancelPin);
  

  if(!dotState){
    if (lastDot) {
      buttonPressed("dot");;  
      lastDot = false;
    }
  }
  else{
    lastDot = true;
  }

  if(!dashState){
    if (lastDash) {
      buttonPressed("dash");
      lastDash = false;
    }
  }
  else{
    lastDash = true;
  }


  if(!okState){
    if (lastOk) {
      startOk = millis();
      buttonPressed("ok");
      lastOk = false;
    }

    else{
      buttonPressed("okHolding");
    }
  }
  else{
    lastOk = true;
  }


  if(!cancelState){
    if(lastCancel){
      startCancel = millis();
      buttonPressed("cancel");
      lastCancel = false;
    }
    else{
      if(screen != HOME){
        buttonPressed("cancelHolding");
      }
    }

  }
  else{
    lastCancel = true;
  }

  showText();

  // Serial.print("last name: ");
  // Serial.println(last_name);
  // Serial.print("message.sender: ");
  // Serial.println(message.sender);
  //Serial.println(message.text);
  for (int i = 0; i < 2; i++) {
    receive(radio, i);
  }
}

void buttonPressed(String button){
  if (screen == RECIEVE) {
    enterHomeScreen(1);
  }

  if (button == "dot") {
    if (screen == HOME) {
      enterHomeScreen(1);
    }

    else if (screen == WRITING) {
      code += ".";
      message.text[collumn] = decodeMorse(code);
    }

    else if (screen == CHANGE_NAME) {
      code += ".";
      message.sender[collumn] = decodeMorse(code);
    }

  }
  
  if (button == "dash") {
    if (screen == HOME) {
      enterHomeScreen(2);
    }

    else if (screen == WRITING) {
      code += "-";
      message.text[collumn] = decodeMorse(code);
    }

    else if (screen == CHANGE_NAME) {
      code += "-";
      message.sender[collumn] = decodeMorse(code);
    }
    
  }

  if(button == "cancel"){

    if(screen == WRITING){
      if(message.text[collumn] == '\0' && collumn >= 0){
        collumn--;  
      }
      message.text[collumn] = '\0';
      code = "";
    }

    else if (screen == CHANGE_NAME) {
      if (message.sender[collumn] == '\0' && collumn >= 0) {
        collumn--;
      }
      message.sender[collumn] = '\0';
      code = "";
    }
  }

  if (button == "cancelHolding") {
    display.clearDisplay();
    display.setCursor(0,21);
    
    holdingCancel = true;
    if (millis() - startCancel > 3000) {
      
        if (millis() - startCancel > 6000) {
          if (screen == HOME) {
            message.text[0] = '\0';
          }
          if (screen == CHANGE_NAME && message.sender[0] == '\0') {
            strcpy(message.sender, last_name);
            last_name[0] = '\0';
          }
          enterHomeScreen(1);
        }
        else if (millis() - startCancel > 5000) {
          display.print("returning?");
        }
        else if (millis() - startCancel > 4000) {
          display.print("returning??");
        }
        else{
          display.print("returning???");
        }
      }
    }
  
  else{
    holdingCancel = false;
  }


  if (button == "ok") {
    if (screen == HOME) {
      if (pointingTo == "write") {
        enterWritingScreen();
      }
      if (pointingTo == "changeName") {
        enterChangeNameScreen();
      }
    }

    else if (screen == WRITING) {
      if (code == "") {
        message.text[collumn] = ' ';
      }
      collumn += 1;
      code = "";
    }

    else if(screen == CHANGE_NAME){

      if (code == "") {
        message.sender[collumn] = ' ';
      }
      collumn += 1;
      code = "";
    }

  }

  if (button == "okHolding") {
    if (millis() - startOk > 3000) {
      display.clearDisplay();
      display.setCursor(0, 21);
      holdingOk = true;

      if (screen == WRITING) {

          if (millis() - startOk > 6000) {
            display.print(F("sending!!!"));
            for (int i = 0; i < 2; i++) {
              if(transmit(message, radio, i)){
                display.clearDisplay();
                display.setCursor(0, 21);
                display.print(F("SENT SUCCESFULLY!!!"));
                display.display();
                delay(2500);
                enterHomeScreen(1);
              }
            }
          
          }

          else if (millis() - startOk > 5000) {
            display.print(F("sending?"));
          }
          
          else if (millis() - startOk > 4000) {
            display.print(F("sending??"));
          }

          else{
            display.print(F("sending???"));
          }
            
          }


      }
      if (screen == CHANGE_NAME) {
        
          if (millis() - startOk > 6000) {
            if (message.sender[0] == '\0') {
              strcpy(message.sender, last_name);
            }
            
            display.print(F("changed!!!"));

            enterHomeScreen(1);
            delay(500);
            
            
          }

          else if (millis() - startOk > 5000) {
            display.print(F("changing?"));
            
          }
          
          else if (millis() - startOk > 4000) {
            display.print(F("changing??"));
          }

          else{
            display.print(F("changing???"));
          } 
    }
  }
  else{
    holdingOk = false;
  }

}


void showText(){
  
  display.setCursor(0, 0);
  if (screen != HOME && screen != RECIEVE && screen != LAST_MESSAGE) {
    if (!holdingOk && !holdingCancel) {//if holding ok or cancel the clearing takes place in the buttonPressed function
      display.clearDisplay();
    }
  }
  if(screen == WRITING){
    display.println("Enter text: ");
    display.print(message.text);
  }
  if (screen == CHANGE_NAME) {
    display.println("Enter your name:");
    display.print(message.sender);
  }
  
  display.display();

}

void enterWritingScreen(){
  screen = WRITING; 
  memset(message.text, 0, sizeof(message.text));

  display.clearDisplay();
  display.setCursor(0, 0);
  display.display();
}

void enterChangeNameScreen(){
  screen = CHANGE_NAME;
  display.clearDisplay();
  display.setCursor(0, 0);
  strcpy(last_name, message.sender);
  
  message.sender[0] = '\0';
  memset(message.sender, 0, sizeof(message.sender));

  display.display();
}

void enterLastMessage(){
  display.clearDisplay();
  display.setCursor(0,0);
  display.print("from: ");
  display.println(recievedMessage.sender);
  display.print("Text: ");
  display.print(recievedMessage.text);
  display.display();
}

void enterHomeScreen(int option){
  screen = HOME;
  collumn = 0;
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print(F("Hello, "));
  display.println(message.sender);
  display.println(F("write message"));
  display.println(F("change name"));
  display.println("last recieved");
  if (option == 1){
    display.setCursor(90, 9);
    display.print(F("<"));
    pointingTo = "write";
  }
  if (option == 2) {
    display.setCursor(90, 16);
    display.print(F("<"));
    pointingTo = "changeName";
  }
  if (option == 3) {
    display.setCursor(90, 23);
    display.print(F("<"));
    pointingTo = "lastMessage";
  }
  display.display();
  
}

char decodeMorse(const String& code) {
  int index = 1;  // START

  for (unsigned int i = 0; i < code.length(); i++) {
    if (code[i] == '-') {
      index = index * 2;
    }
    
     else if (code[i] == '.') {
      index = index * 2 + 1;
    }
    
     else {
      return '?';  // Invalid character
    }

    if (index >= sizeof(tree) - 1) {
      return '?';  // Outside the tree
    }
  }

  return tree[index];
}

boolean transmit(Message &TransmittedMessage, RF24 &radio, int distance){
  radio.openWritingPipe(address);

  if (distance == 0) {
    radio.setPALevel(RF24_PA_LOW);
  }
  else if (distance == 1) {
    radio.setPALevel(RF24_PA_HIGH);
  }
  else{
    radio.setPALevel(RF24_PA_MAX);
  }

  radio.setDataRate(RF24_250KBPS);
  radio.stopListening(); // Set module as transmitter
  //Serial.println("TRANSMITTING");
  //Serial.println(message.sender);
  //Serial.println(message.text);

  char senderToTransmit[32];
  strcpy(senderToTransmit, TransmittedMessage.sender);

  senderToTransmit[sizeof(senderToTransmit) - 1] = '^';

  String messageString = String(TransmittedMessage.text);

  String firstString = messageString.substring(0,30);
  String secondString = messageString.substring(30,60);
  String thirdString = messageString.substring(60, 90);

  char firstPacket[32];
  char secondPacket[32];
  char thirdPacket[32];

  strcpy(firstPacket, firstString.c_str());
  strcpy(secondPacket, secondString.c_str());
  strcpy(thirdPacket, thirdString.c_str());

  firstPacket[31] = '1';
  secondPacket[31] = '2';
  thirdPacket[31] = '3';

  boolean sender = radio.write(senderToTransmit, sizeof(senderToTransmit));
  boolean first = radio.write(firstPacket, 32);
  boolean second = radio.write(secondPacket, 32);
  boolean third = radio.write(thirdPacket, 32);



  
  Serial.print("sender:");
  Serial.println(sender);
  Serial.print("first: ");
  Serial.println(first);
  Serial.print("second: ");
  Serial.println(second);
  Serial.print("third: ");
  Serial.println(third);
  

  return sender && first && second && third;
  
}


boolean receive(RF24 radio, int distance){
  radio.openReadingPipe(0, address);

  char recievedChars[32];

  if (distance == 0) {
    radio.setPALevel(RF24_PA_LOW);
  }
  else if (distance == 1) {
    radio.setPALevel(RF24_PA_HIGH);
  }
  else{
    radio.setPALevel(RF24_PA_MAX);
  }
  
  radio.setDataRate(RF24_250KBPS);
  radio.startListening();

  

  if (radio.available()) {
    radio.read(&recievedChars, sizeof(recievedChars));
    Serial.println(recievedChars[31]);
    if(recievedChars[31] == '^'){
      strcpy(recievedMessage.sender, recievedChars);
      Serial.println("recieved sender");
      
      sender = true;
    }
    if(recievedChars[31] == '1'){
      
      strcat(recievedMessage.text, recievedChars);
      Serial.println("recieved 1");
      first = true;
    }
    if(recievedChars[31] == '2'){
      strcat(recievedMessage.text, recievedChars);
      Serial.println("recieved 2");
      second = true;
    }
    if(recievedChars[31] == '3'){
      strcat(recievedMessage.text, recievedChars);
      Serial.println("recieved 3");
      third = true;
    }
    if(sender && first && second && third){

      sender = false;
      first = false;
      second = false;
      third = false;

      display.clearDisplay();
      display.setCursor(0, 0);
      // Ensures the received text ends safely
      recievedMessage.text[sizeof(recievedMessage.text) - 1] = '\0';

      display.print("from: ");
      display.println(recievedMessage.sender);

      display.print("Text: ");
      display.print(recievedMessage.text);
      display.display();
      screen = RECIEVE;
      digitalWrite(LED_PIN, LOW);
      delay(2500);
      digitalWrite(LED_PIN, HIGH);
      recievedMessage.text[0] = '\0';
      return true;
    }
    

    
  }


  return false;
}