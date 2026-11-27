
/*
  Otto Basic Walking Robot - V1
  Controller: Arduino Uno
  Servos: 4 x SG90

  Servo mapping:
    Left Leg  -> D3
    Right Leg -> D5
    Left Foot -> D6
    Right Foot-> D9

  Commands through Serial Monitor:
    F = Forward
    B = Backward
    L = Turn Left
    R = Turn Right
    S = Stop / Stand
    1 = Test Left Leg
    2 = Test Right Leg
    3 = Test Left Foot
    4 = Test Right Foot
    C = Center all servos

  IMPORTANT:
  - Use an external regulated 5V supply for servos.
  - Connect external servo GND to Arduino GND.
  - Start testing with the robot lifted and servo horns detached.
*/

#include <Servo.h>

// ---------------- SERVO OBJECTS ----------------

Servo leftLeg;
Servo rightLeg;
Servo leftFoot;
Servo rightFoot;

// ---------------- SERVO PINS ----------------

const byte LEFT_LEG_PIN   = 3;
const byte RIGHT_LEG_PIN  = 5;
const byte LEFT_FOOT_PIN  = 6;
const byte RIGHT_FOOT_PIN = 9;

// ---------------- CALIBRATION ----------------
// Start at 90 degrees.
// Adjust offsets later after mounting the servos.

int leftLegOffset   = 0;
int rightLegOffset  = 0;
int leftFootOffset  = 0;
int rightFootOffset = 0;

// Reverse a servo direction if its mechanical orientation requires it.
// false = normal, true = reversed
bool reverseLeftLeg   = false;
bool reverseRightLeg  = false;
bool reverseLeftFoot  = false;
bool reverseRightFoot = false;

// ---------------- ANGLE LIMITS ----------------
// Conservative limits for initial testing.
// Increase/decrease only after checking mechanical clearance.

const int SERVO_MIN_ANGLE = 45;
const int SERVO_MAX_ANGLE = 135;
const int CENTER_ANGLE     = 90;

// ---------------- MOVEMENT SETTINGS ----------------

int stepAngle = 15;           // Walking movement amplitude
int footTilt = 10;            // Foot compensation
int moveDelay = 350;           // Delay between gait poses (ms)
int smoothStepDelay = 10;      // Delay during gradual movement

// Current servo positions
int currentLeftLeg   = CENTER_ANGLE;
int currentRightLeg  = CENTER_ANGLE;
int currentLeftFoot  = CENTER_ANGLE;
int currentRightFoot = CENTER_ANGLE;

// ---------------- FUNCTION DECLARATIONS ----------------

void stand();
void moveServos(int leftLegAngle, int rightLegAngle,
                int leftFootAngle, int rightFootAngle);
void smoothMoveTo(int targetLeftLeg, int targetRightLeg,
                  int targetLeftFoot, int targetRightFoot);
void walkForward();
void walkBackward();
void turnLeft();
void turnRight();
void testServo(byte servoNumber);
void centerAll();
int applyCalibration(int angle, int offset, bool reversed);
int limitAngle(int angle);
void printHelp();

// ---------------- SETUP ----------------

void setup() {
  Serial.begin(9600);

  leftLeg.attach(LEFT_LEG_PIN);
  rightLeg.attach(RIGHT_LEG_PIN);
  leftFoot.attach(LEFT_FOOT_PIN);
  rightFoot.attach(RIGHT_FOOT_PIN);

  delay(500);

  centerAll();

  Serial.println();
  Serial.println("================================");
  Serial.println(" Otto Basic Walking Robot - V1");
  Serial.println(" Arduino Uno / 4 SG90 Servos");
  Serial.println("================================");

  printHelp();
}

// ---------------- MAIN LOOP ----------------

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    // Convert lowercase commands to uppercase
    if (command >= 'a' && command <= 'z') {
      command -= 32;
    }

    switch (command) {
      case 'F':
        Serial.println("Walking forward...");
        walkForward();
        break;

      case 'B':
        Serial.println("Walking backward...");
        walkBackward();
        break;

      case 'L':
        Serial.println("Turning left...");
        turnLeft();
        break;

      case 'R':
        Serial.println("Turning right...");
        turnRight();
        break;

      case 'S':
        Serial.println("Standing / neutral...");
        stand();
        break;

      case 'C':
        Serial.println("Centering all servos...");
        centerAll();
        break;

      case '1':
        testServo(1);
        break;

      case '2':
        testServo(2);
        break;

      case '3':
        testServo(3);
        break;

      case '4':
        testServo(4);
        break;

      case 'H':
        printHelp();
        break;

      default:
        // Ignore line endings, spaces and unknown input
        break;
    }
  }
}

// ---------------- CALIBRATION ----------------

int limitAngle(int angle) {
  if (angle < SERVO_MIN_ANGLE) return SERVO_MIN_ANGLE;
  if (angle > SERVO_MAX_ANGLE) return SERVO_MAX_ANGLE;
  return angle;
}

int applyCalibration(int angle, int offset, bool reversed) {
  angle += offset;

  if (reversed) {
    angle = 180 - angle;
  }

  return limitAngle(angle);
}

// ---------------- SERVO MOVEMENT ----------------

void moveServos(int leftLegAngle, int rightLegAngle,
                 int leftFootAngle, int rightFootAngle) {

  leftLegAngle = applyCalibration(
    leftLegAngle, leftLegOffset, reverseLeftLeg
  );

  rightLegAngle = applyCalibration(
    rightLegAngle, rightLegOffset, reverseRightLeg
  );

  leftFootAngle = applyCalibration(
    leftFootAngle, leftFootOffset, reverseLeftFoot
  );

  rightFootAngle = applyCalibration(
    rightFootAngle, rightFootOffset, reverseRightFoot
  );

  leftLeg.write(leftLegAngle);
  rightLeg.write(rightLegAngle);
  leftFoot.write(leftFootAngle);
  rightFoot.write(rightFootAngle);

  currentLeftLeg = leftLegAngle;
  currentRightLeg = rightLegAngle;
  currentLeftFoot = leftFootAngle;
  currentRightFoot = rightFootAngle;
}

void smoothMoveTo(int targetLeftLeg, int targetRightLeg,
                 int targetLeftFoot, int targetRightFoot) {

  targetLeftLeg = applyCalibration(
    targetLeftLeg, leftLegOffset, reverseLeftLeg
  );

  targetRightLeg = applyCalibration(
    targetRightLeg, rightLegOffset, reverseRightLeg
  );

  targetLeftFoot = applyCalibration(
    targetLeftFoot, leftFootOffset, reverseLeftFoot
  );

  targetRightFoot = applyCalibration(
    targetRightFoot, rightFootOffset, reverseRightFoot
  );

  int startLL = currentLeftLeg;
  int startRL = currentRightLeg;
  int startLF = currentLeftFoot;
  int startRF = currentRightFoot;

  int maxDifference = max(
    max(abs(targetLeftLeg - startLL),
        abs(targetRightLeg - startRL)),
    max(abs(targetLeftFoot - startLF),
        abs(targetRightFoot - startRF))
  );

  // Move all servos gradually together
  for (int i = 1; i <= maxDifference; i++) {

    int newLL = startLL +
      (targetLeftLeg - startLL) * i / maxDifference;

    int newRL = startRL +
      (targetRightLeg - startRL) * i / maxDifference;

    int newLF = startLF +
      (targetLeftFoot - startLF) * i / maxDifference;

    int newRF = startRF +
      (targetRightFoot - startRF) * i / maxDifference;

    leftLeg.write(newLL);
    rightLeg.write(newRL);
    leftFoot.write(newLF);
    rightFoot.write(newRF);

    delay(smoothStepDelay);
  }

  currentLeftLeg = targetLeftLeg;
  currentRightLeg = targetRightLeg;
  currentLeftFoot = targetLeftFoot;
  currentRightFoot = targetRightFoot;
}

// ---------------- STANDING ----------------

void stand() {
  smoothMoveTo(
    CENTER_ANGLE,
    CENTER_ANGLE,
    CENTER_ANGLE,
    CENTER_ANGLE
  );

  delay(200);
}

// ---------------- CENTER ----------------

void centerAll() {
  moveServos(
    CENTER_ANGLE,
    CENTER_ANGLE,
    CENTER_ANGLE,
    CENTER_ANGLE
  );

  delay(500);
}

// ---------------- FORWARD WALK ----------------

void walkForward() {

  // Phase 1: shift and swing
  smoothMoveTo(
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE - footTilt,
    CENTER_ANGLE + footTilt
  );

  delay(moveDelay);

  // Phase 2: reverse sides
  smoothMoveTo(
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE + footTilt,
    CENTER_ANGLE - footTilt
  );

  delay(moveDelay);

  // Return to neutral
  stand();
}

// ---------------- BACKWARD WALK ----------------

void walkBackward() {

  // Phase 1: reverse gait
  smoothMoveTo(
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE - footTilt,
    CENTER_ANGLE + footTilt
  );

  delay(moveDelay);

  // Phase 2
  smoothMoveTo(
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE + footTilt,
    CENTER_ANGLE - footTilt
  );

  delay(moveDelay);

  stand();
}

// ---------------- TURN LEFT ----------------

void turnLeft() {

  smoothMoveTo(
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE,
    CENTER_ANGLE - footTilt,
    CENTER_ANGLE + footTilt
  );

  delay(moveDelay);

  smoothMoveTo(
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE,
    CENTER_ANGLE + footTilt,
    CENTER_ANGLE - footTilt
  );

  delay(moveDelay);

  stand();
}

// ---------------- TURN RIGHT ----------------

void turnRight() {

  smoothMoveTo(
    CENTER_ANGLE,
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE + footTilt,
    CENTER_ANGLE - footTilt
  );

  delay(moveDelay);

  smoothMoveTo(
    CENTER_ANGLE,
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE - footTilt,
    CENTER_ANGLE + footTilt
  );

  delay(moveDelay);

  stand();
}

// ---------------- SERVO TEST ----------------

void testServo(byte servoNumber) {

  Serial.print("Testing servo ");
  Serial.println(servoNumber);

  Servo *selectedServo = nullptr;
  int *currentPosition = nullptr;

  switch (servoNumber) {
    case 1:
      selectedServo = &leftLeg;
      currentPosition = &currentLeftLeg;
      break;

    case 2:
      selectedServo = &rightLeg;
      currentPosition = &currentRightLeg;
      break;

    case 3:
      selectedServo = &leftFoot;
      currentPosition = &currentLeftFoot;
      break;

    case 4:
      selectedServo = &rightFoot;
      currentPosition = &currentRightFoot;
      break;

    default:
      return;
  }

  // Small, conservative test movement
  selectedServo->write(80);
  delay(700);

  selectedServo->write(100);
  delay(700);

  selectedServo->write(90);
  delay(700);

  *currentPosition = 90;

  Serial.println("Servo test complete.");
}

// ---------------- SERIAL HELP ----------------

void printHelp() {
  Serial.println();
  Serial.println("Commands:");
  Serial.println("---------------------------");
  Serial.println("F - Forward gait sequence");
  Serial.println("B - Backward gait sequence");
  Serial.println("L - Turn left sequence");
  Serial.println("R - Turn right sequence");
  Serial.println("S - Stand / neutral");
  Serial.println("C - Center all servos");
  Serial.println("1 - Test left leg servo");
  Serial.println("2 - Test right leg servo");
  Serial.println("3 - Test left foot servo");
  Serial.println("4 - Test right foot servo");
  Serial.println("H - Show help");
  Serial.println("---------------------------");
  Serial.println();
}
