# Smart Irrigation System

An Arduino Uno–based, fully autonomous irrigation controller that monitors soil moisture, rainfall, and ambient temperature/humidity to make prioritized, real-time watering decisions — reducing water waste and manual labor.

Built as a Microprocessor Lab mini-project at Manipal Institute of Technology (Oct 2025).

## Overview

Traditional irrigation (manual watering, flood irrigation) wastes a significant amount of water. This system replaces guesswork with a closed-loop controller: sensors feed real-time data to an ATmega328P, which runs a prioritized decision algorithm and switches a 12V solenoid valve accordingly — with **no manual intervention** and **no host computer required** once deployed.

## System Architecture

The controller polls its inputs, evaluates them against calibrated thresholds, and drives its outputs (valve + LCD) every cycle.

![System Block Diagram](docs/system_block_diagram.png)

**Data flow**
- **Input:** Soil moisture and rain sensors feed analog voltages into the Arduino's ADC. The DHT11 (1-wire) and DS1307 RTC (I²C) provide digital data.
- **Process:** The ATmega328P compares sensor values against calibrated thresholds to determine one of three states: `WATERING`, `SOIL OK`, or `RAINING`.
- **Output:** A digital HIGH/LOW signal drives the relay (and in turn the solenoid valve), while formatted status strings are pushed to the I2C LCD.

**Power:** A single 12V DC adapter powers the whole system — 12V for the solenoid valve, and 5V for the logic (via the Arduino's onboard regulator).

## Hardware Components

| Component | Spec |
|---|---|
| Controller | Arduino Uno R3 (ATmega328P, 16 MHz, 32KB Flash, 5V logic) |
| Soil Sensor | Capacitive Soil Moisture Sensor v1.2 (analog) |
| Rain Sensor | Standard rain detection module (analog) |
| Temp/Humidity | DHT11 (digital, 1-wire) |
| Clock | DS1307 RTC module (I²C, battery-backed) |
| Display | 16x2 character LCD with I2C "backpack" (PCF8574) |
| Relay | 5V 2-channel relay module (HW-383) |
| Actuator | 12V DC normally-closed (NC) solenoid valve |
| Power | 12V 2A DC adapter, barrel jack |

**Why these parts:** the capacitive soil sensor was chosen over a resistive one for corrosion resistance and measurement stability; the rain sensor provides override logic to prevent overwatering; the I2C LCD backpack frees up 14 GPIO pins by needing only SDA/SCL; and the relay provides galvanic isolation between the 5V logic and the 12V actuator circuit for safety.

## Wiring

| Signal | Arduino Pin |
|---|---|
| Soil moisture sensor (analog) | A0 |
| Rain sensor (analog) | A1 |
| DHT11 data | D2 |
| I2C LCD (SDA / SCL) | A4 / A5 |
| DS1307 RTC (SDA / SCL) | A4 / A5 |
| Relay IN (channel 1) | D7 |

> Pin assignments follow the common defaults for this hardware set — double check against your physical build and adjust the `#define`s at the top of the sketch if your wiring differs.

## Control Logic

Rain detection is given priority over soil dryness — the system will never water while rain is detected, even if the soil reads dry.

| Soil State | Rain State | LCD Status | Relay | Valve |
|---|---|---|---|---|
| DRY (> 571) | Dry (> 800) | `Status: WATERING` | ON | OPEN |
| WET (< 571) | Dry (> 800) | `Status: SOIL OK` | OFF | CLOSED |
| DRY (> 571) | Raining (< 800) | `Status: RAINING` | OFF | CLOSED |
| WET (< 571) | Raining (< 800) | `Status: RAINING` | OFF | CLOSED |

Thresholds (`DRY_THRESHOLD = 571`, `RAIN_THRESHOLD = 800`) were determined empirically during testing — see [`firmware/smart_irrigation_system.ino`](firmware/smart_irrigation_system.ino).

## Results

The system was tested across all three logic states and correctly identified and responded to each:

| State | Evidence |
|---|---|
| Raining (rain override) | ![Raining state](docs/test_state_raining.jpeg) |
| Soil OK (idle) | ![Soil OK state](docs/test_state_soil_ok.jpeg) |
| Watering (active) | ![Watering state](docs/test_state_watering.jpeg) |

All four test cases in the logic table above were verified against the physical prototype, confirming the system behaves as a reliable closed-loop controller.

**Deviation encountered:** the solenoid valve initially failed to actuate despite a successful relay click — the valve purchased was rated 230V AC rather than the intended 12V DC. Swapping in the correct 12V DC solenoid resolved the issue.

## Getting Started

1. Install the Arduino IDE (v2.x recommended).
2. Install libraries via Library Manager: `DHT sensor library` (Adafruit), `RTClib` (Adafruit), `LiquidCrystal_I2C`.
3. Wire the components per the [Wiring](#wiring) table above.
4. Open `firmware/smart_irrigation_system.ino`, select **Arduino Uno** as the board, and upload.
5. On first boot the RTC is set to the sketch's compile time — comment out the `rtc.adjust(...)` line in `setup()` after the first upload so the RTC retains its own time across resets.

## Future Scope

- Wireless connectivity (IoT/smartphone app) for remote monitoring and control
- Additional sensors (pH, soil nutrients) to further refine irrigation decisions
- Multi-zone control using the relay module's second channel
- Cloud-based analytics and weather-prediction integration

## Team

Built by Nikunj Malik, Yashas R Kulkarni, Dhruv Pandey, and Alok Sharma — VLSI Design & Technology, Manipal Institute of Technology.

## License

MIT License — see [LICENSE](LICENSE).
