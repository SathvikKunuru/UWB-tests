/*
 * BasicSender.ino - Sends message upon serial terminal input
 */

#include <SPI.h>
#include <DW1000.h>

// connection pins
const uint8_t PIN_RST = 9; // reset pin
const uint8_t PIN_IRQ = 2; // irq pin
const uint8_t PIN_SS = SS; // spi select pin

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
  Serial.print("Transmitting message: "); Serial.println(msg);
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
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();  // remove any extra whitespace/newlines

    if (input) {
      String msg = "#"; 
      msg += sentNum;
      transmitter(msg+"\n"+input);  // Send the message
    }
  }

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