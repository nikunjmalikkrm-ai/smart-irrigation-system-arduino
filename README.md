# smart-irrigation-system-arduino
Closed-loop Arduino-based smart irrigation system using soil, rain and environmental sensors with automatic solenoid valve control.
Smart Irrigation System using Arduino Uno

A fully autonomous, sensor-driven irrigation controller that uses real-time soil moisture, rain detection, temperature, humidity, and clock data to intelligently control a 12V solenoid valve.
This project implements a closed-loop control system for water-efficient agriculture using low-cost hardware and reliable decision logic.

🌱 Problem
Traditional irrigation methods (manual watering, flood irrigation, fixed timers) waste large amounts of water and require constant human supervision. Crops are often watered even when soil is already wet or when it is raining.

This project solves that by building a self-contained smart irrigation system that decides when to water and when not to, automatically.

⚙️ System Overview
The system continuously monitors:
Soil moisture
Rainfall
Temperature & humidity
Real-time clock

Based on calibrated thresholds, the Arduino decides between three states:
State	Condition	Valve
WATERING	Soil dry & no rain	Open
SOIL OK	Soil wet & no rain	Closed
RAINING	Rain detected	Closed

Rain always has the highest priority, preventing over-watering. 

🧠 Core Logic
Two calibrated thresholds control the decision engine:

DRY_THRESHOLD  = 571   (Soil sensor reading > this → Dry)
RAIN_THRESHOLD = 800   (Rain sensor reading < this → Raining)

Truth table:
Soil	Rain	LCD Status	Relay	Valve
Dry	Dry	WATERING	ON	Open
Wet	Dry	SOIL OK	OFF	Closed
Dry	Raining	RAINING	OFF	Closed
Wet	Raining	RAINING	OFF	Closed

🧩 Hardware Used
Component	Purpose
Arduino Uno (ATmega328P)	Main controller
Capacitive Soil Moisture Sensor	Measures soil water content
Rain Sensor Module	Detects rainfall
DHT11	Temperature & humidity
DS1307 RTC	Real-time clock
16x2 I2C LCD	System status display
5V Relay Module	Isolates Arduino from 12V
12V Solenoid Valve	Controls water flow
12V DC Adapter	Power source

🔌 System Architecture
The Arduino reads sensor data, runs a decision algorithm, then controls both the LCD and the relay that drives the solenoid valve.
Power is provided by a single 12V supply:
12V → Solenoid valve
5V (via Arduino regulator) → logic & sensors

🧪 Results
The system was tested in all operational conditions:
Rain detected → valve always closed
Wet soil → valve closed
Dry soil + no rain → valve opened
Real-world tests confirmed that the logic is correctly prioritized and reliably prevents over-watering. 

⚠️ Engineering Challenge Solved
During development, a 230V AC solenoid valve was mistakenly used with a 12V DC supply, causing failure to actuate despite relay switching. Replacing it with a 12V DC solenoid valve fixed the issue and validated the design.
