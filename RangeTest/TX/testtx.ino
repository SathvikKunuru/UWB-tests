/*
 * BasicSender.ino - Sends message upon serial terminal input
 */

#include <SPI.h>
#include <DW1000.h>

// connection pins
const uint8_t PIN_RST = PB_4;  // Reset pin connected to PB_4
const uint8_t PIN_IRQ = PB_1;  // IRQ pin connected to PB_1
const uint8_t PIN_SS = PA_4;

// DEBUG packet sent status and count
volatile boolean sentAck = false;
volatile unsigned long delaySent = 0;
int16_t sentNum = 0; 
DW1000Time sentTime;

void setup() {
  Serial.begin(9600);
  Serial.println(F("### DW1000-arduino-sender ###"));
  
  // initialize the DW1000 module
  DW1000.begin(PIN_IRQ, PIN_RST);
  DW1000.select(PIN_SS);
  Serial.println(F("DW1000 initialized ..."));

  // general configuration
  DW1000.newConfiguration();
  DW1000.setDefaults();
  DW1000.setDeviceAddress(5);
  DW1000.setNetworkId(10);
  DW1000.enableMode(DW1000.MODE_LONGDATA_RANGE_LOWPOWER);
  DW1000.commitConfiguration();
  Serial.println(F("Configuration committed ..."));

  // attach callback for sent messages
  DW1000.attachSentHandler(handleSent);
}

void handleSent() {
  sentAck = true;
}

void transmitter(String msg) {
  Serial.println("Transmitting");
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(msg);
  
  // delay sending the message
  DW1000Time deltaTime = DW1000Time(10, DW1000Time::MILLISECONDS);
  DW1000.setDelay(deltaTime);

  DW1000.startTransmit();
  delaySent = millis();
}

void loop() {
  // Check for serial input to trigger the sending
  
      String msg = "abcdefghij1234567890";
      transmitter(msg); 

  // Continue processing after sending message
  if (sentAck) {
    sentAck = false;
    Serial.print("Message sent successfully, delay [ms]: ");
    Serial.println(millis() - delaySent);

    DW1000Time newSentTime;
    DW1000.getTransmitTimestamp(newSentTime);
    sentTime = newSentTime;

    sentNum++; // Increment message counter for next transmission
  }
}