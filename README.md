# Smart Lighting System (Embedded Systems & IoT Task-1)

An automated smart lighting simulation built with an **Arduino UNO** and a **4-pin LDR sensor module** in **Wokwi**. The system reads ambient light through the module's digital comparator output (`DO`) and switches an LED on or off to conserve energy.

## Repository Contents

- `sketch.ino` — Arduino C++ control sketch and Serial Monitor output
- `diagram.json` — Wokwi circuit and wiring layout
- `README.md` — Project documentation, wiring summary, and task report

---

## 1. Introduction (Research)

### What Is an Embedded System?
An embedded system is a specialized combination of hardware and firmware engineered to execute a dedicated control, sensing, or monitoring task inside a larger product. Unlike a general-purpose desktop computer, it typically runs deterministic code with tight power, cost, and real-time constraints.

### Real-World Applications
- **Smart homes:** Automated lighting, smart thermostats, occupancy sensors, and energy meters
- **Automotive:** Engine control units, ABS, airbag controllers, and automatic headlights
- **Healthcare devices:** Pulse oximeters, infusion pumps, and portable ECG monitors
- **Robotics & industrial systems:** Motor drivers, factory line sensors, and PLC-controlled actuators

### Microcontroller vs. Microprocessor

| Feature | Microcontroller (MCU) | Microprocessor (MPU) |
| :--- | :--- | :--- |
| Integration | CPU, Flash, RAM, timers, and I/O on one chip | Primarily CPU; relies on external RAM, storage, and PMIC |
| Software Stack | Bare-metal firmware or RTOS | Full OS such as Linux or embedded Windows |
| Power & Cost | Low power draw and low unit cost | Higher power budget and overall BOM cost |
| Typical Use | Sensor nodes, appliances, LED/motor control | Gateways, edge AI cameras, HMIs, infotainment |

---

## 2. Component Study

### Microcontrollers
- **Arduino UNO:** Beginner-friendly ATmega328P board with straightforward GPIO and serial debugging, well suited for introductory simulations and prototypes.
- **ESP32:** Dual-core microcontroller with built-in Wi-Fi and Bluetooth for connected IoT dashboards and telemetry.
- **Raspberry Pi Pico:** Compact RP2040/RP2350 microcontroller with Programmable I/O (PIO) for flexible timing tasks.

### Basic Sensors
- **Light Sensor (LDR / Module):** Changes resistance or comparator state with ambient brightness for dusk-to-dawn lighting and display dimming.
- **Motion Sensor (PIR):** Detects changes in infrared radiation to trigger occupancy lighting or security alerts.
- **Temperature Sensor:** Measures thermal levels for fan control, HVAC loops, and threshold warnings.

---

## 3. Mini Project: Smart Lighting System

### Working Principle
1. **Sensing:** The 4-pin LDR sensor module monitors ambient light and drives its `DO` pin using an onboard comparator and trimmer threshold.
2. **Processing:** The Arduino UNO reads `A0` with `digitalRead()`, prints the state to the Serial Monitor, and evaluates the threshold condition.
3. **Actuation:** In this Wokwi configuration, `DO` behaves as active-LOW (`0` triggers `Pin 2` `HIGH` to turn the LED ON; `1` sets `Pin 2` `LOW` to turn the LED OFF).

### Wiring Summary

| Source Component & Pin | Destination Component & Pin | Notes |
| :--- | :--- | :--- |
| LDR Module `VCC` | Arduino UNO `5V` | Module power supply |
| LDR Module `GND` | Arduino UNO `GND` | Direct ground; no resistor on sensor power/ground |
| LDR Module `DO` | Arduino UNO `A0` | Read digitally in `sketch.ino` |
| Arduino UNO `Pin 2` | Red LED Anode (long/bent leg) | Output control signal |
| Red LED Cathode (short/flat leg) | Resistor (`220 ohm` typical) -> `GND` | Current-limiting path for the LED |

### Circuit Screenshots
- Wokwi screenshot for **Bright / LED OFF** (`Sensor State: 1`).
<img width="1920" height="1080" alt="Screenshot 2026-12-27 191250" src="https://github.com/user-attachments/assets/4ae09d77-0292-48de-b76d-198a106337fb" />

- Wokwi screenshot for **Dark / LED ON** (`Sensor State: 0`).
<img width="1920" height="1080" alt="Screenshot 2026-12-27 191304" src="https://github.com/user-attachments/assets/ade6899f-d9bb-4aae-bbb6-1d91bf53a75d" />


### Source Code

```cpp
const int ldrPin = A0;
const int ledPin = 2;

void setup() {
  pinMode(ldrPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int lightStatus = digitalRead(ldrPin);
  Serial.print("Sensor State: ");
  Serial.println(lightStatus);

  // Active-LOW DO output in this Wokwi setup: 0 = dark (LED ON), 1 = bright (LED OFF)
  if (lightStatus == LOW) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  delay(200);
}
