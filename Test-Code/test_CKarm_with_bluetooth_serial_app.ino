#include <Servo.h>

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

// Current servo angles (initialized to safe center positions)
int basePos = 90;
int shoulderPos = 90;
int elbowPos = 90;
int gripperPos = 90;

void setup() {
  Serial.begin(9600); // HC-05 default data baud rate

  baseServo.attach(4);
  shoulderServo.attach(5);
  elbowServo.attach(6);
  gripperServo.attach(7);

  // Move to initial home position
  baseServo.write(basePos);
  shoulderServo.write(shoulderPos);
  elbowServo.write(elbowPos);
  gripperServo.write(gripperPos);

  Serial.println("4-DOF Robot Arm Ready:");
  Serial.println("Commands: B<angle>, S<angle>, E<angle>, G<angle>, H (Home), ? (Status)");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = toupper(Serial.read()); // Read joint letter (B, S, E, G, H, ?)

    // Ignore newline or carriage return characters
    if (cmd == '\n' || cmd == '\r' || cmd == ' ') {
      return;
    }

    if (cmd == 'H') {
      moveSmooth(baseServo, basePos, 90);
      moveSmooth(shoulderServo, shoulderPos, 90);
      moveSmooth(elbowServo, elbowPos, 90);
      moveSmooth(gripperServo, gripperPos, 90);
      Serial.println("Moved to Home (90, 90, 90, 90)");
      return;
    }

    if (cmd == '?') {
      printStatus();
      return;
    }

    // Parse the target angle following the letter
    int targetAngle = Serial.parseInt();
    targetAngle = constrain(targetAngle, 0, 180);

    switch (cmd) {
      case 'B':
        moveSmooth(baseServo, basePos, targetAngle);
        Serial.print("Base -> ");
        Serial.println(basePos);
        break;
      case 'S':
        moveSmooth(shoulderServo, shoulderPos, targetAngle);
        Serial.print("Shoulder -> ");
        Serial.println(shoulderPos);
        break;
      case 'E':
        moveSmooth(elbowServo, elbowPos, targetAngle);
        Serial.print("Elbow -> ");
        Serial.println(elbowPos);
        break;
      case 'G':
        moveSmooth(gripperServo, gripperPos, targetAngle);
        Serial.print("Gripper -> ");
        Serial.println(gripperPos);
        break;
      default:
        Serial.println("Unknown command. Use B, S, E, G + angle (e.g., B120).");
        break;
    }
  }
}

// Moves servo 1 degree at a time to reduce mechanical shock and current spikes
void moveSmooth(Servo &servo, int &currentPos, int targetPos) {
  int step = (targetPos > currentPos) ? 1 : -1;
  while (currentPos != targetPos) {
    currentPos += step;
    servo.write(currentPos);
    delay(15); // Adjust delay (ms) to change arm speed
  }
}

void printStatus() {
  Serial.print("Positions -> B:");
  Serial.print(basePos);
  Serial.print(" S:");
  Serial.print(shoulderPos);
  Serial.print(" E:");
  Serial.print(elbowPos);
  Serial.print(" G:");
  Serial.println(gripperPos);
}
