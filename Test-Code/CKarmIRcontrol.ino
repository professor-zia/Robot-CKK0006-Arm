// CKarmIRcontrol
// IR Receiver on pin 8, Arduino UNO / Nano
// Arduino IDE v2.3.11
// 2026_1202, FZ

// Install: ArduinoIDE > Library Manager > IRremote by shirriff, ArminJo

#include <IRremote.hpp>
#include <Servo.h>

// IR receiver
#define IR_PIN 8

// Servo connections
#define BASE_PIN     4
#define SHOULDER_PIN 5
#define ELBOW_PIN    6
#define GRIPPER_PIN  7

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

// Starting positions
int basePos = 90;
int shoulderPos = 90;
int elbowPos = 90;
int gripperPos = 90;

int stepSize = 5;

// Replace these with your remote's actual
// command codes from the Serial Monitor.
#define BASE_LEFT   0x18
#define BASE_RIGHT  0x0C
#define SHOULDER_UP 0x19
#define SHOULDER_DOWN 0x16
#define ELBOW_UP    0x07
#define ELBOW_DOWN  0x15
#define GRIP_OPEN   0x44
#define GRIP_CLOSE  0x40
#define HOME_BUTTON 0x45

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  baseServo.attach(BASE_PIN);
  shoulderServo.attach(SHOULDER_PIN);
  elbowServo.attach(ELBOW_PIN);
  gripperServo.attach(GRIPPER_PIN);

  moveServos();

  Serial.println("IR Robot Arm Ready!");
}

void moveServos() {
  baseServo.write(basePos);
  shoulderServo.write(shoulderPos);
  elbowServo.write(elbowPos);
  gripperServo.write(gripperPos);
}

void loop() {

  if (IrReceiver.decode()) {

    uint8_t cmd = IrReceiver.decodedIRData.command;

    // Ignore repeat frames
    if (!(IrReceiver.decodedIRData.flags &
          IRDATA_FLAGS_IS_REPEAT)) {

      Serial.print("Button: 0x");
      Serial.println(cmd, HEX);

      switch (cmd) {

        case BASE_LEFT:
          basePos -= stepSize;
          break;

        case BASE_RIGHT:
          basePos += stepSize;
          break;

        case SHOULDER_UP:
          shoulderPos += stepSize;
          break;

        case SHOULDER_DOWN:
          shoulderPos -= stepSize;
          break;

        case ELBOW_UP:
          elbowPos += stepSize;
          break;

        case ELBOW_DOWN:
          elbowPos -= stepSize;
          break;

        case GRIP_OPEN:
          gripperPos += stepSize;
          break;

        case GRIP_CLOSE:
          gripperPos -= stepSize;
          break;

        case HOME_BUTTON:
          basePos = 90;
          shoulderPos = 90;
          elbowPos = 90;
          gripperPos = 90;
          break;
      }

      // Keep servo positions within safe limits
      basePos = constrain(basePos, 10, 170);
      shoulderPos = constrain(shoulderPos, 20, 160);
      elbowPos = constrain(elbowPos, 20, 160);
      gripperPos = constrain(gripperPos, 20, 160);

      moveServos();
    }

    IrReceiver.resume();
  }
}
