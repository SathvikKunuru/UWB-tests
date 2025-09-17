/*
 * BasicSender.ino - Sends message upon button press
 */

#include <SPI.h>
#include <DW1000.h>

// Pin definitions for buttons
const int highButtonPin = 4;  // HIGH button
const int lowButtonPin = 3;   // LOW button

String currentState = "unknown";
// Connection pins for DW1000 module
const uint8_t PIN_RST = 9;    // Reset pin
const uint8_t PIN_IRQ = 2;    // IRQ pin
const uint8_t PIN_SS = SS;    // SPI select pin

// Variables to store the state of the buttons
int highButtonState = 1;
int lowButtonState = 0;
boolean messageStateHigh = false;  // Default state is LOW
unsigned long lastAckTime = 0;
bool ackReceived = false;

// Function prototypes

void setup() {
  Serial.begin(9600);
  Serial.println(F("### DW1000-Sender ###"));
  
  // Initialize the DW1000 module
  DW1000.begin(PIN_IRQ, PIN_RST);
  DW1000.select(PIN_SS);
  Serial.println(F("DW1000 initialized ..."));

  // General DW1000 configuration
  DW1000.newConfiguration();
  DW1000.setDefaults();
  DW1000.setDeviceAddress(5);
  DW1000.setNetworkId(10);
  DW1000.enableMode(DW1000.MODE_LONGDATA_RANGE_LOWPOWER);
  DW1000.commitConfiguration();
  Serial.println(F("Configuration committed ..."));

  // Button pins configuration
  pinMode(highButtonPin, INPUT_PULLUP);
  pinMode(lowButtonPin, INPUT_PULLUP);

  // Attach callback for sent messages
  DW1000.attachSentHandler(handleSent);
  DW1000.attachReceivedHandler(handleReceived); // Attach receive handler
}

void handleSent() {
  Serial.println("Message sent successfully");
}

// Variable to store the last message sent for retransmission
String lastMessage;

void transmitter(String msg) {
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(msg);  // Set the data to be transmitted
  DW1000.startTransmit(); // Transmit the message immediately
  lastMessage = msg; // Store the last message sent
}

void handleReceived() {
  char data[128];  // Buffer to hold the received data
  DW1000.getData(data, sizeof(data));  // Get the data and store it in the buffer
  String ackMessage = String(data);  // Convert data to a string
  
  if (ackMessage.startsWith("{\"status\":\"")) {
    Serial.println("Acknowledgment: " + ackMessage);
    ackReceived = true; // Mark acknowledgment as received
  }
}

void loop() {
  // Read the state of the HIGH and LOW buttons
  highButtonState = digitalRead(highButtonPin);
  lowButtonState = digitalRead(lowButtonPin);

  // If the HIGH button is pressed, latch to HIGH
  if (highButtonState == LOW) {
    messageStateHigh = true;
    Serial.println("HIGH button pressed, transmitting HIGH");
    transmitter("{\"led\":\"HIGH\"}");
    lastAckTime = millis();
    ackReceived = false;  // Reset ack received flag
    delay(50);  // Debounce delay to prevent multiple triggers
  }

  // If the LOW button is pressed, latch to LOW
  if (lowButtonState == LOW) {
    messageStateHigh = false;
    Serial.println("LOW button pressed, transmitting LOW");
    transmitter("{\"led\":\"LOW\"}");
    lastAckTime = millis();
    ackReceived = false;  // Reset ack received flag
    delay(50);  // Debounce delay to prevent multiple triggers
  }

  // Wait for acknowledgment for 1 second
  if (!ackReceived && (millis() - lastAckTime < 1000)) {
    // Wait for the acknowledgment to be processed
  } else if (ackReceived) {
    Serial.println("Acknowledgment received, current state updated.");
  } else {
    Serial.println("No acknowledgment received, retransmitting last state.");
    transmitter(lastMessage); // Retransmit the last message
    lastAckTime = millis(); // Reset timer for next retransmission
  }

  delay(50);  // Delay between continuous operations
}
