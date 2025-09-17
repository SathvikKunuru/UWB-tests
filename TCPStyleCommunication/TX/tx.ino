/*
 * FullDuplexSender.ino - Sends a message and waits for acknowledgment with retransmission
 */

#include <SPI.h>
#include <DW1000.h>

// connection pins
const uint8_t PIN_RST = 9; // reset pin
const uint8_t PIN_IRQ = 2; // irq pin
const uint8_t PIN_SS = SS; // spi select pin

volatile boolean receivedAck = false;
String ackMessage;
int msgCounter = 0;
unsigned long lastSentTime = 0;
const unsigned long ackTimeout = 2000; // Timeout for ACK (in milliseconds)
String lastMessage; // Store the last message for retransmission

void setup() {
  Serial.begin(9600);
  Serial.println(F("### DW1000 Full-Duplex Sender ###"));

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

  // attach callback for received acknowledgment
  DW1000.attachReceivedHandler(handleAckReceived);
  DW1000.attachReceiveFailedHandler(handleError);
}

void handleAckReceived() {
  receivedAck = true;
}

void handleError() {
  Serial.println(F("Error receiving acknowledgment!"));
}

void startReceiver() {
  DW1000.newReceive();
  DW1000.setDefaults();
  DW1000.receivePermanently(true);
  DW1000.startReceive();
}

void startTransmission(String msg) {
  Serial.print(F("Sending message: ")); Serial.println(msg);
  
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(msg);
  DW1000.startTransmit();
  
  // After sending, wait for acknowledgment
  Serial.println(F("Waiting for acknowledgment..."));
  lastSentTime = millis();
  lastMessage = msg; // Store the last message for retransmission
  startReceiver(); // Start listening for an ACK
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim(); // remove any extra whitespace/newlines

    if (input) {
      startTransmission(input); // Send the input message
    }
  }

  // Check for acknowledgment timeout
  if (millis() - lastSentTime > ackTimeout && !receivedAck) {
    Serial.println(F("Acknowledgment not received, retransmitting..."));
    startTransmission(lastMessage); // Resend the last message
  }

  if (receivedAck) {
    DW1000.getData(ackMessage);
    Serial.print(F("Acknowledgment received: ")); Serial.println(ackMessage);
    receivedAck = false;
  }
}
