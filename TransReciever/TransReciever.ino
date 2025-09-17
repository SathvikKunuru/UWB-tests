#include <SPI.h>
#include <DW1000.h>

// Connection pins
const uint8_t PIN_RST = 9; // Reset pin
const uint8_t PIN_IRQ = 2; // IRQ pin
const uint8_t PIN_SS = SS; // SPI select pin

// Status flags
volatile boolean received = false;
String message;
int16_t sentNum = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("### DW1000 Full-Duplex Sender-Receiver ###"));

  // Initialize the DW1000 module
  DW1000.begin(PIN_IRQ, PIN_RST);
  DW1000.select(PIN_SS);
  Serial.println(F("DW1000 initialized ..."));

  // General configuration
  DW1000.newConfiguration();
  DW1000.setDefaults();
  DW1000.setDeviceAddress(6); // Change address for sender/receiver distinction
  DW1000.setNetworkId(10);
  DW1000.enableMode(DW1000.MODE_LONGDATA_RANGE_LOWPOWER);
  DW1000.commitConfiguration();
  Serial.println(F("Configuration committed ..."));

  // Attach callbacks
  DW1000.attachReceivedHandler(handleReceived);
  
  // Start continuous reception
  startReceiver();
}

void handleReceived() {
  received = true;
}

void startReceiver() {
  DW1000.newReceive();
  DW1000.setDefaults();
  DW1000.receivePermanently(true); // Continuous reception
  DW1000.startReceive();
}

void transmitter(String msg) {
  Serial.print("Transmitting message: "); Serial.println(msg);
  DW1000.newTransmit();
  DW1000.setDefaults();
  DW1000.setData(msg);
  DW1000.startTransmit();
}

void loop() {
  // Check for serial input to trigger the sending
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim(); // Remove any extra whitespace/newlines

    if (input.length() > 0) {
      String msg = "#"; 
      msg += sentNum;
      msg += "\n";
      msg += input; // Append the serial input
      transmitter(msg); // Send the message
      sentNum++; // Increment message counter
    }
  }

  // Check if a message has been received
  if (received) {
    DW1000.getData(message);
    Serial.print("Received message: "); Serial.println(message);
    received = false; // Reset the received flag
  }
}
