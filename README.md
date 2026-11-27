
# 🤖 Otto Basic Walking Robot

A simple 3D-printed walking robot built using Arduino Uno and four servo motors. The project focuses on assembling the robot, controlling its legs and feet, and implementing basic walking and turning movements.

---

## 📌 Project Overview

Otto Basic Walking Robot is a small biped robot made using 3D-printed mechanical parts. It uses four SG90 servo motors to control its two legs and two feet, while an Arduino Uno handles movement control.

The first version is designed to be simple and functional. The goal is to make the robot stand, walk forward and backward, and turn left and right without adding unnecessary electronics or complicated features.

The robot will be assembled using the 3D-printed parts already available, with servo calibration and mechanical alignment performed during the build.

---

## 🎯 Objective

- Build a working walking robot using 3D-printed parts.
- Use Arduino Uno as the main controller.
- Control four servo motors for leg and foot movement.
- Implement a standing/neutral position.
- Implement forward and backward walking.
- Implement left and right turning.
- Keep the robot low-cost and easy to modify.
- Add sensors and advanced features only after basic movement works.

---

## 🔧 Components Required

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno R3 | 1 | Main controller |
| SG90 9g Servo Motor | 4 | Controls the two legs and two feet |
| 5V Regulated Power Supply | 1 | External power for servo motors |
| USB Cable for Arduino Uno | 1 | Programming and initial board power |
| Jumper Wires | 10–20 | Electrical connections |
| 3D Printed Otto Robot Parts | Existing set | Robot head, body, legs, feet and mounts |
| Servo Horns and Screws | 4 sets | Connect servo shafts to mechanical parts |
| M2 Screws and Nuts | As required | Assemble printed parts |
| Small Phillips Screwdriver | 1 | Mechanical assembly |
| Cable Ties | 5–10 | Wire management |
| HC-SR04 Ultrasonic Sensor | 1 (optional, later) | Obstacle detection in future version |
| Battery Pack | 1 (later) | Portable power after bench testing |

---

## ⚙️ Working Principle

The robot uses four servo motors to produce walking movements.

- Two servos control the left and right legs.
- Two servos control the left and right feet.
- Arduino Uno sends position signals to each servo.
- Coordinated servo movements shift the robot's body and reposition its feet to create walking motion.

### Basic Movement

1. The servos move to their calibrated starting positions.
2. The robot shifts its weight toward one side.
3. One leg moves while the foot adjusts its position.
4. The robot shifts weight to the opposite side.
5. The opposite leg performs the next step.
6. Repeating this sequence produces walking.

The exact servo angles and timing will be calibrated according to the printed mechanism.

---

## 🧩 3D Printed Parts

The robot will be assembled using the custom 3D-printed parts already available.

The printed components form the main body, head, legs, feet, servo mounts, and mechanical joints.

### Main Mechanical Sections

- **Head:** Upper robot structure. The ultrasonic sensor can be installed here in a future version.
- **Body:** Central frame connecting the upper structure and legs.
- **Left Leg:** Controlled by one servo motor.
- **Right Leg:** Controlled by one servo motor.
- **Left Foot:** Controlled by one servo motor.
- **Right Foot:** Controlled by one servo motor.
- **Servo Mounts:** Hold the motors in position.
- **Mechanical Linkages:** Transfer servo movement to the robot joints.

The exact mounting positions will be identified during assembly and test fitting.

### Mechanical Assembly Notes

- Inspect each printed part for cracks, warping, blocked holes, and sharp edges.
- Test-fit servos and screws before tightening.
- Center servos before installing horns.
- Avoid overtightening screws into printed plastic.
- Keep wires away from moving joints and servo horns.
- Do not glue mechanical joints until the fit and movement have been checked.
- Disconnect power before changing linkage or horn positions.

---

## 🔌 Circuit Connections

The Otto Basic V1 robot uses an Arduino Uno to control four SG90 servo motors. The servos are responsible for the movement of the two legs and two feet.

The Arduino provides the control signals, while a separate regulated 5V power supply provides power to the servo motors. This prevents the high current drawn by the servos from passing through the Arduino board.

### Arduino Uno Pin Connections

| Servo | Robot Joint | Arduino Signal Pin |
|---|---|---|
| Servo 1 | Left Leg | D3 |
| Servo 2 | Right Leg | D5 |
| Servo 3 | Left Foot | D6 |
| Servo 4 | Right Foot | D9 |

### Servo Motor Wiring

Each SG90 servo motor has three wires:

| Servo Wire | Connection |
|---|---|
| Brown / Black | GND (Ground) |
| Red | External regulated 5V supply |
| Orange / Yellow / White | Arduino digital signal pin |

Wire colors may vary depending on the servo manufacturer. Verify the servo wiring before connecting power.

### Servo Connection Table

| Servo | Signal Wire | Power (+) | Ground (-) |
|---|---|---|---|
| Left Leg | Arduino D3 | External 5V | External GND |
| Right Leg | Arduino D5 | External 5V | External GND |
| Left Foot | Arduino D6 | External 5V | External GND |
| Right Foot | Arduino D9 | External 5V | External GND |

### 🔋 External Servo Power Supply

All four servo motors are powered using a separate regulated 5V DC power supply.

| Power Connection | Connect To |
|---|---|
| External +5V | Red wires of all four servos |
| External GND | Brown/Black wires of all four servos |
| External GND | Arduino Uno GND |
| Arduino USB | Arduino power and programming during initial testing |

**Recommended servo power supply:**

- Output voltage: Regulated 5V DC
- Current rating: Minimum 3A
- Recommended capacity: 4A for additional headroom

### ⚠️ Important Power Safety

- Do not power all four servos directly from the Arduino Uno 5V pin.
- Use a separate regulated 5V power supply for the servos.
- Connect the external servo power supply GND to Arduino GND (common ground).
- Do not connect the external servo supply's positive output to the Arduino 5V pin when the Arduino is powered through USB.
- Switch off power before changing servo wiring.
- Check the polarity of the power supply before connecting the servos.
- If a servo buzzes continuously, becomes hot, or reaches a mechanical stop, disconnect power and inspect the mechanism.

### 📐 Wiring Diagram

```text
                  MAC / COMPUTER
                       │
                   USB Cable
                       │
                       ▼
              ┌─────────────────┐
              │   ARDUINO UNO   │
              │                 │
              │  D3 ─────────────── Signal (Left Leg)
              │  D5 ─────────────── Signal (Right Leg)
              │  D6 ─────────────── Signal (Left Foot)
              │  D9 ─────────────── Signal (Right Foot)
              │                 │
              │  GND ───────┐  │
              └─────────────┼──┘
                            │
                            │ COMMON GROUND
                            │
              ┌─────────────┴──────────────┐
              │                            │
              ▼                            ▼
      EXTERNAL 5V SUPPLY (+)       EXTERNAL GND (-)
              │                            │
       ┌──────┼──────┼──────┐             │
       │      │      │      │             │
       ▼      ▼      ▼      ▼             │
      Red    Red    Red    Red           │
       │      │      │      │             │
    ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐      │
    │ S1  │ │ S2  │ │ S3  │ │ S4  │      │
    │SG90 │ │SG90 │ │SG90 │ │SG90 │      │
    └─────┘ └─────┘ └─────┘ └─────┘      │
       │      │      │      │             │
    Brown/Black servo ground wires ────────┘

    S1 Signal → Arduino D3 (Left Leg)
    S2 Signal → Arduino D5 (Right Leg)
    S3 Signal → Arduino D6 (Left Foot)
    S4 Signal → Arduino D9 (Right Foot)
```

### 📝 Wiring Summary

1. Connect the left leg servo signal wire to Arduino D3.
2. Connect the right leg servo signal wire to Arduino D5.
3. Connect the left foot servo signal wire to Arduino D6.
4. Connect the right foot servo signal wire to Arduino D9.
5. Connect all four servo red wires to the external regulated 5V positive output.
6. Connect all four servo brown/black wires to external power GND.
7. Connect the external power supply GND to Arduino Uno GND.
8. Connect Arduino Uno to the computer using USB.
9. Verify every connection before switching on the external servo supply.

### 🧪 Initial Wiring Test

For the first test, only one servo will be connected.

| Connection | Pin / Supply |
|---|---|
| Servo Signal | Arduino D3 |
| Servo Red Wire | External regulated 5V |
| Servo Brown/Black Wire | External GND |
| External Supply GND | Arduino GND |
| Arduino Power | USB from computer |

The first servo will be tested independently before connecting the remaining three servos.

---

## 💻 Program Code

The robot will be programmed using Arduino IDE and C/C++.

The code will be developed in stages:

1. Individual servo testing.
2. Servo center calibration.
3. Standing position.
4. Forward walking.
5. Backward walking.
6. Left turning.
7. Right turning.

The Arduino Servo library will be used to control servo positions.

### Planned Firmware Functions

| Function | Description |
|---|---|
| `servoTest()` | Test each servo individually |
| `calibrateServos()` | Configure servo neutral positions and offsets |
| `stand()` | Move robot to its neutral standing position |
| `walkForward()` | Execute forward gait |
| `walkBackward()` | Execute backward gait |
| `turnLeft()` | Execute left-turn movement |
| `turnRight()` | Execute right-turn movement |
| `stopRobot()` | Stop gait and return to neutral if safe |

---

## 📊 Expected Output

| Operation | Expected Result |
|---|---|
| Servo Testing | Each servo moves independently |
| Stand | Robot moves to neutral standing position |
| Forward | Robot walks forward |
| Backward | Robot walks backward |
| Turn Left | Robot performs left-turn movement |
| Turn Right | Robot performs right-turn movement |
| Stop | Robot returns to neutral position when safe |

---

## 🧪 Development and Testing

The robot will be developed and tested step by step.

### Phase 1 — Electronics Testing

- Connect Arduino Uno.
- Test USB programming.
- Test each servo individually.
- Verify external power supply.
- Check for Arduino resets or servo jitter.

### Phase 2 — Servo Calibration

- Move each servo to the center position.
- Install servo horns in the correct orientation.
- Determine the safe movement range.
- Record servo offsets.
- Check that joints do not hit mechanical limits.

### Phase 3 — Mechanical Assembly

- Identify all printed components.
- Install servos into their mounts.
- Assemble legs and feet.
- Assemble the body and head.
- Route wires safely.
- Check joint movement.

### Phase 4 — Walking Implementation

- Implement neutral position.
- Develop forward walking.
- Develop backward walking.
- Tune movement timing.
- Test the robot on a flat surface.

### Phase 5 — Turning

- Implement left turning.
- Implement right turning.
- Adjust gait and servo angles.
- Improve repeatability.

### Phase 6 — Power Testing

- Test all servos moving together.
- Check current demand and power stability.
- Check servo heating.
- Verify that the Arduino does not reset.
- Test portable power only after bench testing.

### Phase 7 — Optional Sensor Integration

- Mount the ultrasonic sensor.
- Test distance readings.
- Add basic obstacle detection.
- Implement simple obstacle response.

---

## 🛠️ Applications

- Robotics learning and experimentation.
- Arduino-based robotics projects.
- Demonstration of servo-based locomotion.
- Mechanical design and 3D printing.
- Learning embedded programming.
- Testing basic walking algorithms.

---

## ✅ Advantages

- Simple and beginner-friendly design.
- Low-cost hardware.
- Uses commonly available components.
- Customizable 3D-printed structure.
- Easy to modify mechanical parts.
- Modular electronics and firmware.
- Can be upgraded with additional sensors later.

---

## ⚠️ Limitations

- Limited servo torque.
- Walking stability depends on servo calibration and mechanical alignment.
- No IMU or advanced balancing system in the initial version.
- Servo movement may require tuning for different surfaces.
- Battery life and portable power depend on servo load.
- Basic timed walking is less adaptive than sensor-based movement.

---

## 🚀 Future Scope

- Ultrasonic obstacle detection.
- Bluetooth control.
- Wi-Fi control.
- Mobile application.
- IMU integration.
- Improved walking algorithms.
- Autonomous movement.
- Sound and buzzer feedback.
- Advanced balance and motion control.

---

## 🏁 Conclusion

Otto Basic Walking Robot is a simple biped robot designed to demonstrate basic robotic movement using Arduino Uno and servo motors.

The project starts with a minimal hardware setup and focuses on making the robot stand, walk, and turn reliably. By developing the electronics, mechanical assembly, calibration, and movement algorithms separately, the robot can be built and debugged more easily.

Once basic walking is achieved, additional sensors and features can be introduced in future versions.

---

## 👨‍💻 Project Details

| Parameter | Details |
|---|---|
| Project Name | Otto Basic Walking Robot |
| Controller | Arduino Uno R3 |
| Programming | Arduino C/C++ |
| IDE | Arduino IDE |
| Actuators | 4 × SG90 Servo Motors |
| Servo Control | Arduino Servo Library |
| Power | External Regulated 5V Servo Supply |
| Mechanical Design | 3D Printed Parts |
| Robot Type | Biped Walking Robot |
| Version | Basic V1 |
| Buzzer | Not Included |
| Wireless | Not Included |
| Ultrasonic Sensor | Planned for Future Version |
| Status | Hardware Planning and Assembly |

---

## 📁 Project Structure

```text
Otto_Basic_Walking_Robot/
│
├── README.md
│
├── hardware/
│   ├── components.md
│   ├── wiring.md
│   └── assembly.md
│
├── firmware/
│   ├── servo_test/
│   ├── servo_calibration/
│   └── otto_basic_v1/
│
└── docs/
    ├── testing.md
    └── development_notes.md
```

---

## 📌 Current Status

- [x] Arduino Uno selected
- [x] Four servo motors selected
- [x] Buzzer excluded from initial build
- [x] Basic walking selected as V1 target
- [x] External servo power planned
- [x] Ultrasonic sensor postponed
- [x] Initial Arduino servo pin mapping decided
- [x] Initial wiring plan documented
- [ ] Identify and map printed parts
- [ ] Confirm servo models
- [ ] Obtain / verify external 5V servo supply
- [ ] Test all four servos
- [ ] Calibrate servo positions
- [ ] Complete mechanical assembly
- [ ] Implement basic walking
- [ ] Implement turning
- [ ] Test robot stability

---

## 📝 Build Notes

Record assembly decisions, measurements, wiring changes, servo offsets, and test observations here as the project develops. Update the README when a planned feature has actually been implemented and tested.

---
