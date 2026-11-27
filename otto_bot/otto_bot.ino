/*
  Otto Basic Walking Robot - V1.1 (Ultrasonic Sensor Integration)
  Controller: Arduino Uno R3
  Servos: 4 x SG90 (Micro Servos)
  Sensor: HC-SR04 Ultrasonic Distance Sensor

  Servo Pin Mapping:
    Left Leg  (Hip)   -> Arduino Digital Pin 3  (PWM)
    Right Leg (Hip)   -> Arduino Digital Pin 5  (PWM)
    Left Foot (Ankle) -> Arduino Digital Pin 6  (PWM)
    Right Foot(Ankle) -> Arduino Digital Pin 9  (PWM)

  Ultrasonic Sensor Pin Mapping:
    TRIG -> Arduino Digital Pin 10 (Output)
    ECHO -> Arduino Digital Pin 11 (Input)

  Power Configuration:
    - Arduino powered through USB during development.
    - 4 x SG90 Servos powered through a SEPARATE regulated 5V DC power supply (3A+).
    - HC-SR04 sensor powered from Arduino 5V and GND.
    - COMMON GROUND: External 5V PSU GND must be connected to Arduino GND.
    - DO NOT power all 4 servos from the Arduino 5V pin!

  Serial Commands (9600 Baud):
    F = Forward (with obstacle check)
    B = Backward
    L = Turn Left
    R = Turn Right
    S = Stop / Stand
    C = Center all servos (90 degrees)
    1 = Test Left Leg Servo (D3)
    2 = Test Right Leg Servo (D5)
    3 = Test Left Foot Servo (D6)
    4 = Test Right Foot Servo (D9)
    D = Display current distance
    O = Obstacle detection test
    H = Help
*/

#include <Servo.h>

// ---------------- SERVO OBJECTS ----------------

Servo leftLeg;
Servo rightLeg;
Servo leftFoot;
Servo rightFoot;

// ---------------- HARDWARE PIN DEFINITIONS ----------------

// Servo pins
const byte LEFT_LEG_PIN    = 3;
const byte RIGHT_LEG_PIN   = 5;
const byte LEFT_FOOT_PIN   = 6;
const byte RIGHT_FOOT_PIN  = 9;

// HC-SR04 Ultrasonic sensor pins
const byte ULTRASONIC_TRIG_PIN = 10;
const byte ULTRASONIC_ECHO_PIN = 11;

// ---------------- CALIBRATION & OFFSETS ----------------
// Start at 90 degrees.
// Adjust offsets later after mounting servos to align legs and feet.

int leftLegOffset   = 0;
int rightLegOffset  = 0;
int leftFootOffset  = 0;
int rightFootOffset = 0;

// Reverse servo direction if mechanical orientation requires it.
// false = normal, true = reversed
bool reverseLeftLeg   = false;
bool reverseRightLeg  = false;
bool reverseLeftFoot  = false;
bool reverseRightFoot = false;

// ---------------- ANGLE LIMITS ----------------
// Conservative limits to prevent mechanical collisions with 3D printed parts.

const int SERVO_MIN_ANGLE = 45;
const int SERVO_MAX_ANGLE = 135;
const int CENTER_ANGLE    = 90;

// ---------------- MOVEMENT SETTINGS ----------------

int stepAngle       = 15;   // Walking movement amplitude (degrees)
int footTilt        = 10;   // Foot tilt compensation (degrees)
int moveDelay       = 350;  // Delay between gait poses (ms)
int smoothStepDelay = 10;   // Delay per interpolation step (ms)

// Current calibrated servo positions
int currentLeftLeg   = CENTER_ANGLE;
int currentRightLeg  = CENTER_ANGLE;
int currentLeftFoot  = CENTER_ANGLE;
int currentRightFoot = CENTER_ANGLE;

// ---------------- ULTRASONIC SETTINGS ----------------

// Obstacle threshold: robot stops forward movement if obstacle is <= this distance
const float OBSTACLE_DISTANCE = 20.0; // centimeters (easily configurable)

// Constant returned when sensor times out or measurement is invalid
const float INVALID_DISTANCE  = -1.0; // cm

// Sensor timeout: 30ms (~500 cm max range) prevents pulseIn from hanging
const unsigned long ULTRASONIC_TIMEOUT = 30000UL; // microseconds

// ---------------- FUNCTION DECLARATIONS ----------------

void stand();
void centerAll();
void moveServos(int leftLegAngle, int rightLegAngle,
                int leftFootAngle, int rightFootAngle);
void smoothMoveTo(int targetLeftLeg, int targetRightLeg,
                  int targetLeftFoot, int targetRightFoot);
void walkForward();
void walkBackward();
void turnLeft();
void turnRight();
void testServo(byte servoNumber);
float getDistanceCM();
bool isObstacleDetected(float distance);
void printObstacleStatus();
int applyCalibration(int angle, int offset, bool reversed);
int limitAngle(int angle);
void printHelp();

// ---------------- SETUP ----------------

void setup() {
  Serial.begin(9600);

  // Initialize ultrasonic sensor pins
  pinMode(ULTRASONIC_TRIG_PIN, OUTPUT);
  pinMode(ULTRASONIC_ECHO_PIN, INPUT);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  // Attach servo motors to assigned PWM pins
  leftLeg.attach(LEFT_LEG_PIN);
  rightLeg.attach(RIGHT_LEG_PIN);
  leftFoot.attach(LEFT_FOOT_PIN);
  rightFoot.attach(RIGHT_FOOT_PIN);

  delay(500);

  // Center all servos to calibrated standing position
  centerAll();

  Serial.println();
  Serial.println(F("========================================="));
  Serial.println(F("  Otto Basic Walking Robot - V1.1"));
  Serial.println(F("  Arduino Uno R3 / 4 x SG90 Servos"));
  Serial.println(F("  HC-SR04 Ultrasonic Sensor Integrated"));
  Serial.println(F("========================================="));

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
        Serial.println(F("Command: Walk Forward"));
        walkForward();
        break;

      case 'B':
        Serial.println(F("Command: Walk Backward"));
        walkBackward();
        break;

      case 'L':
        Serial.println(F("Command: Turn Left"));
        turnLeft();
        break;

      case 'R':
        Serial.println(F("Command: Turn Right"));
        turnRight();
        break;

      case 'S':
        Serial.println(F("Command: Stop / Stand"));
        stand();
        break;

      case 'C':
        Serial.println(F("Command: Center All Servos (90 deg)"));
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

      case 'D': {
        Serial.println(F("Command: Read Distance"));
        float dist = getDistanceCM();
        if (dist < 0.0f) {
          Serial.println(F("  Result: Invalid reading (No echo / Out of range)."));
        } else {
          Serial.print(F("  Current Distance: "));
          Serial.print(dist, 1);
          Serial.println(F(" cm"));
        }
        break;
      }

      case 'O':
        Serial.println(F("Command: Obstacle Detection Test"));
        printObstacleStatus();
        break;

      case 'H':
        printHelp();
        break;

      default:
        // Ignore whitespace, newlines, and unmapped characters
        break;
    }
  }
}

// ---------------- ULTRASONIC DISTANCE MEASUREMENT ----------------

/*
  Measures distance using HC-SR04 ultrasonic sensor.
  - Generates a clean 10-microsecond trigger pulse.
  - Reads echo pulse duration with a 30ms timeout to prevent hanging.
  - Computes distance in centimeters (speed of sound = ~343 m/s).
  - Returns INVALID_DISTANCE (-1.0) if timeout occurs or reading is out of range.
  - Invalid readings are explicitly NOT treated as obstacles.
*/
float getDistanceCM() {
  // Ensure trigger pin is LOW before pulsing
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send 10-microsecond HIGH trigger pulse
  digitalWrite(ULTRASONIC_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASONIC_TRIG_PIN, LOW);

  // Measure duration of HIGH pulse on ECHO pin with 30ms timeout
  unsigned long duration = pulseIn(ULTRASONIC_ECHO_PIN, HIGH, ULTRASONIC_TIMEOUT);

  // If no echo received or timeout occurs
  if (duration == 0) {
    return INVALID_DISTANCE;
  }

  // Distance in cm = (duration / 2) * speed_of_sound_cm_per_us
  // speed_of_sound = 343 m/s = 0.0343 cm/us -> duration * 0.0343 / 2 = duration / 58.3
  float distance = (float)duration * 0.0343f / 2.0f;

  // HC-SR04 valid measurement range is approximately 2 cm to 400 cm
  if (distance < 2.0f || distance > 400.0f) {
    return INVALID_DISTANCE;
  }

  return distance;
}

/*
  Determines if an obstacle is within the detection threshold.
  Important: Invalid measurements (< 0) are NOT interpreted as obstacles.
*/
bool isObstacleDetected(float distance) {
  if (distance < 0.0f) {
    return false; // Invalid or out-of-range readings are not obstacles
  }
  return (distance <= OBSTACLE_DISTANCE);
}

/*
  Diagnostic obstacle test reporting current distance and threshold comparison.
*/
void printObstacleStatus() {
  float dist = getDistanceCM();

  Serial.println(F("--- Obstacle Detection Report ---"));
  Serial.print(F("  Configured Threshold: "));
  Serial.print(OBSTACLE_DISTANCE, 1);
  Serial.println(F(" cm"));

  if (dist < 0.0f) {
    Serial.println(F("  Sensor Reading: Invalid (No echo received / Out of range)"));
    Serial.println(F("  Obstacle Status: NOT detected (Invalid readings ignored)"));
  } else {
    Serial.print(F("  Sensor Reading: "));
    Serial.print(dist, 1);
    Serial.println(F(" cm"));

    if (isObstacleDetected(dist)) {
      Serial.println(F("  Obstacle Status: *** DETECTED (PATH BLOCKED) ***"));
    } else {
      Serial.println(F("  Obstacle Status: CLEAR (Path open)"));
    }
  }
  Serial.println(F("---------------------------------"));
}

// ---------------- ANGLE CLAMPING & CALIBRATION ----------------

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

  currentLeftLeg   = leftLegAngle;
  currentRightLeg  = rightLegAngle;
  currentLeftFoot  = leftFootAngle;
  currentRightFoot = rightFootAngle;
}

/*
  Gradually moves all servos together to target angles.
  Includes protection against division by zero when maxDifference is zero.
*/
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

  // Bug Fix: If already at target angles, write directly and return to prevent division by zero
  if (maxDifference <= 0) {
    leftLeg.write(targetLeftLeg);
    rightLeg.write(targetRightLeg);
    leftFoot.write(targetLeftFoot);
    rightFoot.write(targetRightFoot);
    currentLeftLeg   = targetLeftLeg;
    currentRightLeg  = targetRightLeg;
    currentLeftFoot  = targetLeftFoot;
    currentRightFoot = targetRightFoot;
    return;
  }

  // Move all servos gradually together
  for (int i = 1; i <= maxDifference; i++) {

    int newLL = startLL +
      (long)(targetLeftLeg - startLL) * i / maxDifference;

    int newRL = startRL +
      (long)(targetRightLeg - startRL) * i / maxDifference;

    int newLF = startLF +
      (long)(targetLeftFoot - startLF) * i / maxDifference;

    int newRF = startRF +
      (long)(targetRightFoot - startRF) * i / maxDifference;

    leftLeg.write(newLL);
    rightLeg.write(newRL);
    leftFoot.write(newLF);
    rightFoot.write(newRF);

    delay(smoothStepDelay);
  }

  currentLeftLeg   = targetLeftLeg;
  currentRightLeg  = targetRightLeg;
  currentLeftFoot  = targetLeftFoot;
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

// ---------------- FORWARD WALK WITH OBSTACLE DETECTION ----------------

/*
  Forward walking behavior:
  1. Measures distance in front of the robot.
  2. If an obstacle is detected within OBSTACLE_DISTANCE (20 cm):
     - Stops forward walking immediately.
     - Returns to standing neutral pose.
     - Prints distance and clear warning to Serial Monitor.
     - Does not advance.
  3. If clear, executes one forward gait cycle.
  4. Also verifies distance mid-gait between phase 1 and phase 2.
*/
void walkForward() {
  // 1. Initial distance check before walking
  float dist = getDistanceCM();

  if (isObstacleDetected(dist)) {
    Serial.println();
    Serial.println(F(">>> WARNING: OBSTACLE DETECTED IN FRONT! <<<"));
    Serial.print(F("  Distance: "));
    Serial.print(dist, 1);
    Serial.print(F(" cm (Threshold: "));
    Serial.print(OBSTACLE_DISTANCE, 1);
    Serial.println(F(" cm)"));
    Serial.println(F("  Forward movement blocked. Standing safely."));
    stand();
    return;
  }

  // Phase 1: Shift weight and swing right leg forward
  smoothMoveTo(
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE - footTilt,
    CENTER_ANGLE + footTilt
  );

  delay(moveDelay);

  // 2. Mid-cycle check before completing next step
  dist = getDistanceCM();
  if (isObstacleDetected(dist)) {
    Serial.println();
    Serial.println(F(">>> WARNING: OBSTACLE DETECTED MID-GAIT! <<<"));
    Serial.print(F("  Distance: "));
    Serial.print(dist, 1);
    Serial.println(F(" cm. Aborting forward step."));
    stand();
    return;
  }

  // Phase 2: Reverse weight shift and swing left leg forward
  smoothMoveTo(
    CENTER_ANGLE - stepAngle,
    CENTER_ANGLE + stepAngle,
    CENTER_ANGLE + footTilt,
    CENTER_ANGLE - footTilt
  );

  delay(moveDelay);

  // Return to neutral standing posture
  stand();
}

// ---------------- BACKWARD WALK ----------------

void walkBackward() {
  // Phase 1: Reverse gait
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

// ---------------- INDIVIDUAL SERVO TEST ----------------

void testServo(byte servoNumber) {
  Serial.print(F("Testing servo "));
  Serial.println(servoNumber);

  Servo *selectedServo = nullptr;
  int *currentPosition = nullptr;
  int offset = 0;
  bool reversed = false;

  switch (servoNumber) {
    case 1:
      selectedServo = &leftLeg;
      currentPosition = &currentLeftLeg;
      offset = leftLegOffset;
      reversed = reverseLeftLeg;
      Serial.println(F("  -> Left Leg (Pin D3)"));
      break;

    case 2:
      selectedServo = &rightLeg;
      currentPosition = &currentRightLeg;
      offset = rightLegOffset;
      reversed = reverseRightLeg;
      Serial.println(F("  -> Right Leg (Pin D5)"));
      break;

    case 3:
      selectedServo = &leftFoot;
      currentPosition = &currentLeftFoot;
      offset = leftFootOffset;
      reversed = reverseLeftFoot;
      Serial.println(F("  -> Left Foot (Pin D6)"));
      break;

    case 4:
      selectedServo = &rightFoot;
      currentPosition = &currentRightFoot;
      offset = rightFootOffset;
      reversed = reverseRightFoot;
      Serial.println(F("  -> Right Foot (Pin D9)"));
      break;

    default:
      Serial.println(F("Invalid servo number (must be 1 to 4)."));
      return;
  }

  // Small conservative test movement with calibration limits applied
  int testAngle1 = applyCalibration(80, offset, reversed);
  int testAngle2 = applyCalibration(100, offset, reversed);
  int centerPos  = applyCalibration(CENTER_ANGLE, offset, reversed);

  selectedServo->write(testAngle1);
  delay(700);

  selectedServo->write(testAngle2);
  delay(700);

  selectedServo->write(centerPos);
  delay(700);

  *currentPosition = centerPos;

  Serial.println(F("Servo test complete (returned to center)."));
}

// ---------------- SERIAL HELP ----------------

void printHelp() {
  Serial.println();
  Serial.println(F("Available Commands:"));
  Serial.println(F("----------------------------------------------"));
  Serial.println(F("  F - Walk Forward (with obstacle detection)"));
  Serial.println(F("  B - Walk Backward"));
  Serial.println(F("  L - Turn Left"));
  Serial.println(F("  R - Turn Right"));
  Serial.println(F("  S - Stand / Neutral posture"));
  Serial.println(F("  C - Center all servos (90 degrees)"));
  Serial.println(F("  1 - Test Left Leg servo (D3)"));
  Serial.println(F("  2 - Test Right Leg servo (D5)"));
  Serial.println(F("  3 - Test Left Foot servo (D6)"));
  Serial.println(F("  4 - Test Right Foot servo (D9)"));
  Serial.println(F("  D - Display current ultrasonic distance"));
  Serial.println(F("  O - Test obstacle detection status"));
  Serial.println(F("  H - Show this help menu"));
  Serial.println(F("----------------------------------------------"));
  Serial.print(F("Obstacle threshold: "));
  Serial.print(OBSTACLE_DISTANCE, 1);
  Serial.println(F(" cm"));
  Serial.println();
}
