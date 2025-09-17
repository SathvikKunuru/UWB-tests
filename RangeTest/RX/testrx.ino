/*
 * BasicReceiver.ino - Continuously listening receiver
 */

#include <SPI.h>
#include <DW1000.h>

// connection pins
const uint8_t PIN_RST = 9; // reset pin
const uint8_t PIN_IRQ = 2; // irq pin
const uint8_t PIN_SS = SS; // spi select pin

// DEBUG packet received status and count
volatile boolean received = false;
volatile boolean error = false;
volatile int16_t numReceived = 0; 
String message;

void setup() {
  pinMode(LED_BUILTIN,OUTPUT);
  digitalWrite(LED_BUILTIN,HIGH);
  Serial.begin(9600);
  Serial.println(F("### DW1000-arduino-receiver ###"));
  
  // initialize the DW1000 module
  DW1000.begin(PIN_IRQ, PIN_RST);
  DW1000.select(PIN_SS);
  Serial.println(F("DW1000 initialized ..."));

  // general configuration
  DW1000.newConfiguration();
  DW1000.setDefaults();
  DW1000.setDeviceAddress(6);
  DW1000.setNetworkId(10);
  DW1000.enableMode(DW1000.MODE_LONGDATA_RANGE_LOWPOWER);
  DW1000.commitConfiguration();
  Serial.println(F("Configuration committed ..."));

  // attach callbacks for received messages and errors
  DW1000.attachReceivedHandler(handleReceived);
  DW1000.attachReceiveFailedHandler(handleError);

  // start continuous reception
  receiver();
}

void handleReceived() {
  received = true;
}

void handleError() {
  error = true;
}

void receiver() {
  DW1000.newReceive();
  DW1000.setDefaults();
  DW1000.receivePermanently(true); // continuous reception
  DW1000.startReceive();
}

void loop() {
  digitalWrite(LED_BUILTIN,HIGH);
  // Check if a message has been received
  if (received) {
    DW1000.getData(message);
    if (message=="abcdefghij1234567890"){
      digitalWrite(LED_BUILTIN,HIGH);
    }else{
      digitalWrite(LED_BUILTIN,LOW);
    }
    Serial.println("Received");
    received = false;
  }

  // Handle errors, if any
  if (error) {
    Serial.println("Error receiving message");
    error = false;
    digitalWrite(LED_BUILTIN,LOW);
  }
}
