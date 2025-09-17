/*
 * BasicReceiver.ino - Continuously listening receiver
 */

#include <SPI.h>
#include <DW1000.h>

// Updated connection pins for Nucleo-F207ZG
const uint8_t PIN_RST = PB_4;  // Reset pin connected to PB_4
const uint8_t PIN_IRQ = PB_1;  // IRQ pin connected to PB_1
const uint8_t PIN_SS = PA_4;   // SPI select pin, you can update this to another pin if needed
const int ledPin = PC_2;       // LED pin connected to PA_0

// DEBUG packet received status and count
volatile boolean received = false;
String message;
String Current = "LOW";

unsigned long lastMessageTime = 0; // Variable to store the last time a message was sent
const unsigned long messageInterval = 10000; // 10 seconds

void setup() {
  // Initialize LED pin
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);  // Ensure LED is OFF
  
  Serial.begin(9600);
  Serial.println(F("### DW1000-Receiver ###"));
  
  // Initialize the DW1000 module
  DW1000.begin(PIN_IRQ, PIN_RST);
  DW1000.select(PIN_SS);
  Serial.println(F("DW1000 initialized ..."));

  // General configuration
  DW1000.newConfiguration();
  DW1000.setDefaults();
  DW1000.setDeviceAddress(6);
  DW1000.setNetworkId(10);
  DW1000.enableMode(DW1000.MODE_LONGDATA_RANGE_LOWPOWER);
  DW1000.commitConfiguration();
  Serial.println(F("Configuration committed ..."));

  // Attach callbacks for received messages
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

void loop() {
  // Check if a message has been received
  if (received) {
    char data[128];  // Buffer to hold the received data
    DW1000.getData((byte*)data, sizeof(data));  
    message = String(data);  // Convert data to a string

    // Check if the received message is "led":"HIGH" or "led":"LOW"
    if (message == "{\"led\":\"HIGH\"}") {
      digitalWrite(ledPin, HIGH);  // Turn ON the LED
      Serial.println("Received HIGH: LED ON");
      Current = "HIGH";
    } 
    else if (message == "{\"led\":\"LOW\"}") {
      digitalWrite(ledPin, LOW);  // Turn OFF the LED
      Serial.println("Received LOW: LED OFF");
      Current = "LOW";
    } 
    else {
      Serial.println("Unknown message received: " + message);
    }

    received = false;  // Reset the received flag
    transmitter(Current);
  }

  if (millis() - lastMessageTime >= messageInterval) {
    lastMessageTime = millis(); // Update the last message time
    // Call your transmit function or send your message here
    transmitter(Current);
    Serial.println("Sent Status Update " + Current);
  }
}

// Function to transmit messages
void transmitter(String msg) {
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(msg);  // Set the data to be transmitted
  DW1000.startTransmit(); // Transmit the message immediately
}
