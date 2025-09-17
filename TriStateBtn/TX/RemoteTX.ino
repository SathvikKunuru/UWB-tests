/*
 * BasicSender.ino - Sends message upon button press
 */

#include <SPI.h>
#include <DW1000.h>

// Pin definitions for buttons
const int highButtonPin = 4;  // HIGH button
const int lowButtonPin = 3;   // LOW button

// Connection pins for DW1000 module
const uint8_t PIN_RST = 7;    // Reset pin
const uint8_t PIN_IRQ = 6;    // IRQ pin
const uint8_t PIN_SS = SS;    // SPI select pin
volatile boolean received = false;

String Current="unknown";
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
  DW1000.attachReceivedHandler(handleReceived);
  receiver();
}

void handleReceived() {
  received = true;
}

void receiver() {
  DW1000.newReceive();
  DW1000.setDefaults();
  DW1000.receivePermanently(true);  // Continuous reception
  DW1000.startReceive();
}

void handleSent() {
  Serial.println("Message sent successfully");
}

void transmitter(String msg) {
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(msg);  // Set the data to be transmitted
  DW1000.startTransmit(); // Transmit the message immediately
}


void loop() {
  // Read the state of the HIGH and LOW buttons
  if (received){
    char data[128]; 
  DW1000.getData((byte*)data, sizeof(data));
  if (String(data)=="HIGH"){
    Current="HIGH";
  }
  else if (String(data)=="LOW"){
    Current="LOW";
  }
  Serial.println("Current mode from Reciever : " + Current);
  received=false;
  }
  highButtonState = digitalRead(highButtonPin);
  lowButtonState = digitalRead(lowButtonPin);

  // If the HIGH button is pressed, latch to HIGH
  if (highButtonState == LOW) {
    messageStateHigh = true;
    Serial.println("HIGH button pressed, transmitting HIGH");
    transmitter("{\"led\":\"HIGH\"}");
    delay(50);  // Debounce delay to prevent multiple triggers
  }

  // If the LOW button is pressed, latch to LOW
  if (lowButtonState == LOW) {
    messageStateHigh = false;
    Serial.println("LOW button pressed, transmitting LOW");
    transmitter("{\"led\":\"LOW\"}");
    delay(50);  // Debounce delay to prevent multiple triggers
  }

  
  delay(50);  // Delay between continuous operations
}

