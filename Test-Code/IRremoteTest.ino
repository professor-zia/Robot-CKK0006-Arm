// IRremoteTest
// IR Receiver on pin 8, Arduino UNO / Nano
// Arduino IDE v2.3.11
// 2026_1202, FZ

// Install: ArduinoIDE > Library Manager > IRremote by shirriff, ArminJo
#include <IRremote.hpp>

#define IR_RECEIVE_PIN 8

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  Serial.println("IR Receiver Test Started");
  Serial.println("Press any button on your IR remote...");
}

void loop() {
  if (IrReceiver.decode()) {

    Serial.print("IR Command: 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);

    Serial.print("Protocol: ");
    Serial.println(getProtocolString(
      IrReceiver.decodedIRData.protocol
    ));

    Serial.println("--------------------");

    IrReceiver.resume();
  }
}
