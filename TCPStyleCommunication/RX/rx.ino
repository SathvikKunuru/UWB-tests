/*
 * FullDuplexReceiver.ino - Receives a message and sends an acknowledgment
 */

#include <SPI.h>
#include <DW1000.h>

// connection pins
const uint8_t PIN_RST = 9; // reset pin
const uint8_t PIN_IRQ = 2; // irq pin
const uint8_t PIN_SS = SS; // spi select pin

volatile boolean received = false;
volatile boolean error = false;
String message;
int ackCounter = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("### DW1000 Full-Duplex Receiver ###"));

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

  // attach callback for (successfully) received messages
  DW1000.attachReceivedHandler(handleReceived);
  DW1000.attachReceiveFailedHandler(handleError);
  DW1000.attachErrorHandler(handleError);

  // start the receiver
  startReceiver();
}

void handleReceived() {
  received = true;
}

void handleError() {
  error = true;
}

void startReceiver() {
  DW1000.newReceive();
  DW1000.setDefaults();
  DW1000.receivePermanently(true);
  DW1000.startReceive();
}

void sendAcknowledgment() {
  String ackMsg = "ACK: " + String(ackCounter++);
  Serial.println(F("Sending acknowledgment..."));
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(ackMsg);
  DW1000.startTransmit();
  Serial.println(F("Acknowledgment sent!"));
}

void loop() {
  delay(1000); // Small delay to simulate processing time

  if (received) {
    DW1000.getData(message);
    Serial.print(F("Received message: ")); Serial.println(message);

    // Send acknowledgment after receiving a message
    sendAcknowledgment();

    received = false; // reset flag
    startReceiver(); // Restart receiver to listen for more messages
  }

  if (error) {
    Serial.println(F("Error receiving a message!"));
    error = false;
    startReceiver(); // restart receiver
  }
}
