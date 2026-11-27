# 🤖 Otto Basic Walking Robot — V1.1 (Ultrasonic Sensor Integration)

A 3D-printed biped walking robot built using an **Arduino Uno R3**, four **SG90 micro servos**, and an **HC-SR04 ultrasonic distance sensor** for active obstacle detection and automatic stop behavior.

---

## 📌 Project Overview

Otto Basic Walking Robot is an open-hardware biped robot built with 3D-printed mechanical parts. It uses four SG90 servo motors to actuate its two legs (hip pitch/yaw) and two feet (ankle roll), while an Arduino Uno executes gait timing, serial command interpretation, and distance monitoring.

In **Version 1.1**, the robot integrates an **HC-SR04 ultrasonic sensor** mounted in the head cavity. The robot detects obstacles in front of it and automatically aborts forward movement, safely returning to an upright standing posture when an obstacle is within 20 cm.

---

## 🎯 Key Capabilities & Objectives

- **Bipedal Locomotion:** Implements coordinated forward, backward, left-turn, right-turn, and standing postures.
- **Active Obstacle Detection:** Pre-stride and mid-stride distance monitoring using the HC-SR04 sensor.
- **Automatic Stop Behavior:** Automatically blocks forward walking if an obstacle is within the configurable detection threshold (20 cm).
- **Power Decoupling:** Complete separation of high-current inductive servo power (external 5V 3A+) from logic power, eliminating brownout resets.
- **Software Trim Calibration:** Software offset variables (`leftLegOffset`, `rightLegOffset`, etc.) and reversal flags to compensate for mechanical 3D-printing tolerances without unscrewing horns.
- **Serial Telemetry & Diagnostic Interface:** Interactive 9600-baud command console for gait control, live distance measurements, and individual joint sweeps.

---

## 🔧 Components Required

| Component | Quantity | Purpose | Power Rail |
|---|---:|---|---|
| **Arduino Uno R3** | 1 | Main microcontroller board (ATmega328P) | USB (5V) during dev |
| **SG90 9g Micro Servos** | 4 | 2 for hips/legs, 2 for ankles/feet | **External Regulated 5V (3A+)** |
| **HC-SR04 Ultrasonic Sensor** | 1 | Distance measuring and obstacle detection | **Arduino 5V & GND** |
| **5V Regulated Power Supply** | 1 | Dedicated high-current supply for 4 servos | Wall adapter / DC-DC (3A–4A) |
| **USB Cable (Type A to B)** | 1 | Programming and Serial Monitor connection | Computer USB |
| **3D-Printed Otto Frame** | 1 Set | Head housing, chassis body, 2 legs, 2 feet | Mechanical structure |
| **Servo Horns & Screws** | 4 Sets | Mechanical coupling to joints | Hardware |
| **M2 Self-Tapping Screws** | Assorted | Servo and body mounting | Hardware |
| **Jumper Wires & Breadboard**| 15–20 | Signal routing and power distribution | Breadboard / DuPont wires |

---

## 🔌 Hardware Pin Mapping

| Component / Joint | Joint Action | Arduino Uno Pin | Power Rail | Ground |
|---|---|---|---|---|
| **Left Leg Servo** | Hip Pitch / Swivel | **D3** (PWM) | External +5V | Common GND |
| **Right Leg Servo** | Hip Pitch / Swivel | **D5** (PWM) | External +5V | Common GND |
| **Left Foot Servo** | Ankle Roll / Tilt | **D6** (PWM) | External +5V | Common GND |
| **Right Foot Servo** | Ankle Roll / Tilt | **D9** (PWM) | External +5V | Common GND |
| **Ultrasonic TRIG** | Sensor Trigger Pulse | **D10** (Output) | Arduino +5V | Arduino GND |
| **Ultrasonic ECHO** | Sensor Echo Pulse | **D11** (Input) | Arduino +5V | Arduino GND |

---

## 🔋 Power Distribution & Electrical Safety

```text
                  COMPUTER / WORKSTATION
                           │
                       USB Cable
                           │
                           ▼
                  ┌─────────────────┐
                  │   ARDUINO UNO   │
                  │                 │
                  │  D3 ─────────────── PWM Signal (Left Leg)
                  │  D5 ─────────────── PWM Signal (Right Leg)
                  │  D6 ─────────────── PWM Signal (Left Foot)
                  │  D9 ─────────────── PWM Signal (Right Foot)
                  │  D10 ────────────── TRIG Pulse (HC-SR04)
                  │  D11 ────────────── ECHO Pulse (HC-SR04)
                  │  5V  ────────────── VCC (HC-SR04 ~15mA)
                  │  GND ───────┐   │
                  └─────────────┼───┘
                                │
                                │ COMMON GROUND BUS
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
```

### ⚠️ Critical Electrical Rules
1. **Never power the 4 servos from the Arduino 5V pin.** Peak stall current can exceed 2.5A, which will burn the Arduino's linear regulator or cause continuous brownout resets.
2. **Common Ground Connection:** Always bridge the negative terminal (GND) of the external 5V servo supply to an Arduino GND pin. Without this common ground, PWM timing floats and servos jitter violently.
3. **HC-SR04 Power:** The ultrasonic sensor draws only ~15mA and is powered safely from the Arduino's 5V and GND pins.

---

## ⚙️ Obstacle Detection & Walking Logic

The firmware implements deterministic distance monitoring:

1. **Measurement Function (`getDistanceCM()`):**
   - Transmits a 10 $\mu\text{s}$ trigger pulse on pin `D10`.
   - Reads the echo pulse duration on pin `D11` with a `30000` $\mu\text{s}$ timeout (preventing the program from locking up if no echo returns).
   - Computes distance: $\text{Distance (cm)} = \frac{\text{duration} \times 0.0343}{2}$.
   - Filters invalid readings ($< 2\text{ cm}$ or $> 400\text{ cm}$) and returns `-1.0` (`INVALID_DISTANCE`).
   - **Invalid readings are never treated as obstacles.**

2. **Obstacle Detection Behavior (`walkForward()`):**
   - **Pre-Step Check:** Measures distance before initiating motion. If an obstacle is detected within `OBSTACLE_DISTANCE` (default: **20.0 cm**), the step is cancelled, the robot holds its standing pose (`stand()`), and a warning is printed to the Serial Monitor.
   - **Mid-Gait Verification:** Checks distance again between Phase 1 and Phase 2 of the walking cycle. If an obstacle appears mid-stride, the remaining phase is aborted and the robot safely returns to `stand()`.
   - Forward motion remains blocked as long as the obstacle remains in front.

---

## 💻 Serial Command Interface (9600 Baud)

Open the Arduino Serial Monitor at **9600 Baud** (Line ending: *Newline* or *No line ending*):

| Key | Command | Description |
|:---:|---|---|
| `F` | **Walk Forward** | Executes forward gait with active obstacle checking |
| `B` | **Walk Backward** | Executes backward gait cycle |
| `L` | **Turn Left** | Pivots robot body to the left |
| `R` | **Turn Right** | Pivots robot body to the right |
| `S` | **Stand / Stop** | Returns all servos to calibrated neutral upright posture |
| `C` | **Center Servos** | Forces all 4 servos to absolute 90.0° for physical horn mounting |
| `1` | **Test Left Leg** | Sweeps Left Leg servo on D3 ($80^\circ \to 100^\circ \to 90^\circ$) |
| `2` | **Test Right Leg** | Sweeps Right Leg servo on D5 ($80^\circ \to 100^\circ \to 90^\circ$) |
| `3` | **Test Left Foot** | Sweeps Left Foot servo on D6 ($80^\circ \to 100^\circ \to 90^\circ$) |
| `4` | **Test Right Foot**| Sweeps Right Foot servo on D9 ($80^\circ \to 100^\circ \to 90^\circ$) |
| `D` | **Read Distance** | Displays current measured ultrasonic distance in cm |
| `O` | **Obstacle Test** | Diagnoses obstacle status vs threshold (Clear / Blocked / Invalid) |
| `H` | **Help Menu** | Prints command list and active obstacle threshold |

---

## 🛠️ Step-by-Step Commissioning & Testing

### Test 1: Electrical Initialization & Serial Test
1. Connect Arduino Uno via USB.
2. Select **Tools > Board > Arduino Uno** and select your COM/USB port.
3. Upload `otto_bot/otto_bot.ino`.
4. Open Serial Monitor at **9600 Baud**. Confirm the V1.1 banner and command menu appear.

### Test 2: Servo Centering & Zeroing (Crucial Step!)
1. Power external 5V servo supply.
2. Send command `C` in Serial Monitor. All servo shafts rotate to 90°.
3. While powered at 90°, press plastic horns onto the output splines:
   - **Feet (Ankles):** Horns horizontal, parallel to the sole.
   - **Legs (Hips):** Horns vertical, pointing straight down.
4. Fasten center retention screws.

### Test 3: Sensor Distance Testing
1. Send command `D` with an open path $\to$ Reports $> 50\text{ cm}$.
2. Place a flat obstacle at measured distances and send `D`:
   - 10 cm $\to$ Output: `~9.5 - 10.5 cm`
   - 20 cm $\to$ Output: `~19.0 - 21.0 cm`
   - 30 cm $\to$ Output: `~29.0 - 31.0 cm`
3. Point into an empty room $\to$ Reports invalid/out-of-range without crashing.

### Test 4: Obstacle Detection Test
1. Place an object **15 cm** in front of the robot.
2. Send command `O` $\to$ Reports `*** DETECTED (PATH BLOCKED) ***`.
3. Send command `F` $\to$ Robot immediately aborts forward step, stays in `stand()`, and prints warning:
   ```text
   >>> WARNING: OBSTACLE DETECTED IN FRONT! <<<
     Distance: 15.2 cm (Threshold: 20.0 cm)
     Forward movement blocked. Standing safely.
   ```
4. Move obstacle away ($> 30\text{ cm}$) and send `F` $\to$ Robot performs forward step smoothly.

---

## 🐛 Bug Fixes in Version 1.1

- **Division by Zero Protection:** Fixed crash in `smoothMoveTo()` when `maxDifference <= 0` (e.g. calling `stand()` when already standing).
- **RAM Optimization:** Wrapped all serial string constants in `F()` macro, freeing dynamic RAM from 88% down to **12%** (1,790 bytes free).
- **PulseIn Timeout:** Added 30 ms timeout to prevent the sensor routine from blocking execution if an echo wire disconnects.
- **Invalid Distance Handling:** Out-of-bounds readings return `-1.0` and are explicitly excluded from obstacle triggers.

---

## 📁 Repository Structure

```text
otto_bot/
├── README.md                              # This documentation
├── index.html                             # Clean, interactive web manual & gait simulator
├── Otto_Bot_Technical_Documentation.pdf   # Complete 9-page compiled engineering manual
└── otto_bot/
    └── otto_bot.ino                       # Complete Arduino Uno C++ firmware (V1.1)
```

---

## 📌 Project Status

- [x] Arduino Uno R3 controller selected
- [x] Four SG90 servo motors selected
- [x] External 5V regulated servo power supply architecture established
- [x] Common ground electrical topology verified
- [x] HC-SR04 ultrasonic sensor integrated on pins D10/D11
- [x] Pre-step and mid-step obstacle detection stop logic implemented
- [x] Division-by-zero bug fixed in servo interpolation
- [x] Memory optimized with PROGMEM `F()` macros (12% dynamic RAM)
- [x] Interactive web documentation and 9-page technical PDF manual produced
- [ ] Physical chassis mounting and horn zeroing
- [ ] Trim calibration for physical surface friction
- [ ] Version 2.0: Autonomous obstacle avoidance steering (turn left/right when blocked)
