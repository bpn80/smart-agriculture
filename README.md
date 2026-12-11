# Smart Agriculture with ESP32

Monitor soil moisture and greenhouse temperature/humidity, then control a low-voltage irrigation pump with a safe relay interface.

**Difficulty:** Beginner–Intermediate  
**Estimated build time:** 3–5 hours

## 1. What you will learn
- Read a real-world sensor using ESP32 GPIO / ADC / digital interfaces.
- Understand sensor limitations and calibration.
- Build a low-voltage embedded control or monitoring node.
- Organise firmware and Python mock data in a reproducible project.
- Diagnose wiring, power and communication faults.

## 2. Prerequisites
- Basic C/C++ and Python; basic electronics and serial communication.
- Windows, macOS or Linux computer with USB port.
- Arduino IDE 2.x or PlatformIO; Python 3.10+.
- Optional: Wi-Fi access for future telemetry integration.

## 3. Parts required
| Component | Quantity | Purpose | Approx. cost (INR) | Where to buy |
|---|---:|---|---:|---|
| ESP32 DevKit V1 | 1 | Wi-Fi controller | ₹450–700 | [Add local supplier link](#) |
| Capacitive soil-moisture sensor (analog) | 1 | Soil moisture proxy measurement | ₹150–300 | [Add local supplier link](#) |
| DHT22 module | 1 | Air temperature and relative humidity | ₹180–350 | [Add local supplier link](#) |
| 3.3 V-compatible relay module | 1 | Switch a low-voltage pump supply | ₹100–250 | [Add local supplier link](#) |
| Low-voltage DC pump | 1 | Demonstration irrigation pump | ₹150–350 | [Add local supplier link](#) |
| External pump supply matched to pump | 1 | Power pump separately | ₹150–350 | [Add local supplier link](#) |
| Breadboard and jumper wires | 1 set | Low-voltage connections | ₹100–200 | [Add local supplier link](#) |

Costs are indicative India-market estimates, not quotations. Check exact board and breakout variants before purchase.

## 4. Introduction / theory
The capacitive soil sensor produces an analog voltage that changes with soil moisture. It is a relative sensor: calibrate dry and wet readings in your own soil rather than treating raw ADC values as universal percentages. The DHT22 sends digital temperature and humidity data using a single-wire timing protocol. The ESP32 applies a threshold with hysteresis and a maximum run-time limit, then drives a relay input. A Wi-Fi/MQTT layer can be added after local control is proven.

### Concept diagram
```mermaid
flowchart LR
 Soil[Capacitive soil probe] --> ESP[ESP32 ADC1]
 DHT[DHT22] --> ESP
 ESP --> Rule[Threshold + hysteresis + timeout]
 Rule --> Relay[Relay module]
 Relay --> Pump[Low-voltage DC pump]
 ESP --> Telemetry[Serial / optional MQTT]
```
**Figure 1.** System block diagram showing the sensing, controller and output path.

## 5. Circuit diagram / wiring sketch and pin table
![Generic ESP32 wiring overview](docs/diagrams/wiring.svg)

**Figure 2.** Generic color-coded wiring overview. This is a generated schematic-style SVG, **not a Fritzing diagram**; actual Fritzing part assets were not used.

| Component Pin | ESP32 GPIO / connection |
|---|---|
| Soil sensor AO | GPIO34 (ADC1) |
| DHT22 DATA | GPIO4 |
| Relay IN | GPIO26 |
| Sensor VCC | 3V3 (check module rating) |
| All low-voltage grounds | GND (common reference) |

**Safety:** ESP32 GPIO is 3.3 V logic and is not 5 V tolerant. Verify sensor output voltage before connecting. Use a divider or level shifter where needed. Connect grounds for low-voltage signal reference. Do not switch mains loads on a breadboard. For pump projects, use a separately powered, fused, low-voltage DC pump and a correctly rated driver/relay; keep water away from electronics.

Classic ESP32 ADC2 pins can conflict with Wi-Fi; use ADC1 pins such as GPIO34 for analog input. Avoid boot-strapping pins for external circuitry that may force an unintended level during reset. Confirm your exact ESP32 board pinout.

### Data-flow diagram
```mermaid
flowchart TD
 Sensors --> Sampling[Read and validate]
 Sampling --> Cal[Calibrate ADC to relative %]
 Cal --> Decision[Hysteresis + safety timeout]
 Decision --> Actuator[Relay / pump]
 Sampling --> Log[Serial or MQTT telemetry]
```
**Figure 3.** Sensor acquisition and telemetry flow.

### Firmware flowchart
```mermaid
flowchart TD
 A([Boot]) --> B[Set relay OFF]
 B --> C[Read soil and DHT22]
 C --> D{Sensor values valid?}
 D -- No --> E[Keep pump OFF / report fault]
 D -- Yes --> F{Moisture below start threshold?}
 F -- Yes --> G[Pump ON]
 F -- No --> H{Above stop threshold?}
 H -- Yes --> I[Pump OFF]
 H -- No --> J[Keep current state]
 G --> K{Maximum run time reached?}
 J --> K
 I --> L[Print telemetry]
 E --> L
 K -- Yes --> I
 K -- No --> L
 L --> C
```
**Figure 4.** Firmware decision and sampling sequence.

## 6. Software setup
1. Install Arduino IDE 2.x or PlatformIO.
2. Install Espressif ESP32 Arduino core **3.0.7** (verify availability and compatibility in Boards Manager).
3. Install libraries: DHT sensor library by Adafruit 1.4.6; Adafruit Unified Sensor 1.1.15; ESP32 Arduino core 3.0.7 (Arduino IDE Boards Manager). Pin and API compatibility should be rechecked against your installed core before teaching.
4. Open `firmware/smart_agriculture.ino`.
5. Select ESP32 Dev Module, correct COM port and 115200 baud.
6. Upload; open Serial Monitor. PlatformIO configuration is in `firmware/platformio.ini`.

## 7. Step-by-step build procedure
### Step 1 — Prepare the controller
- **Goal:** Confirm ESP32 board and USB cable
- **Action:** Install board package and select ESP32 Dev Module
- **Expected result:** Board appears in IDE
- **Check yourself:** Can you identify 3V3, GND and GPIO labels?

### Step 2 — Wire sensors
- **Goal:** Connect low-voltage sensors using Figure 2
- **Action:** Follow pin table; leave actuator supply disconnected
- **Expected result:** Sensor wiring is complete
- **Check yourself:** Have you checked each module voltage?

### Step 3 — Upload firmware
- **Goal:** Run local sensor firmware
- **Action:** Install listed libraries and upload
- **Expected result:** Serial output appears at 115200 baud
- **Check yourself:** Do raw readings change when sensor conditions change?

### Step 4 — Calibrate and validate
- **Goal:** Set realistic sensor thresholds
- **Action:** Record multiple dry/wet or clean/changed-air samples
- **Expected result:** Values respond plausibly
- **Check yourself:** Have you documented calibration conditions?

### Step 5 — Run mock simulation
- **Goal:** Practice without physical hardware
- **Action:** Run python software/mock_data.py
- **Expected result:** Synthetic telemetry prints every two seconds
- **Check yourself:** Can you distinguish synthetic values from measured data?


## 8. Full code and how it works
The complete starter firmware is in `firmware/`. Open the `.ino` file; it is intentionally kept as a source file rather than duplicated in this README.

### Code walkthrough
- **Pin constants:** Keep GPIO assignments in one place for easy board adaptation.
- **Setup:** Initialise Serial, ADC, sensor bus and safe output state.
- **Sampling:** Read sensors at a fixed interval.
- **Validation / conversion:** Convert raw values only using documented calibration.
- **Output:** Print telemetry; extend with MQTT after local validation.

## 9. Demonstration
Expected serial output is representative only; actual readings depend on calibration and hardware.
```text
soil_raw=2400 soil=38% temp=28.4C humidity=61.0% pump=OFF
```
Dashboard layout suggestion: sensor cards, time-series charts, device health and last-update timestamp. Dashboard integration is an extension; do not assume it is already configured.

![Dashboard screenshot placeholder](images/dashboard-placeholder.png)

### Optional MQTT/device-server sequence
```mermaid
sequenceDiagram
 participant ESP as ESP32
 participant MQTT as MQTT Broker (optional extension)
 participant UI as Node-RED / Dashboard
 ESP->>MQTT: Publish sensor JSON
 MQTT-->>UI: Deliver topic message
 UI-->>ESP: Optional manual command
 ESP->>ESP: Validate command and apply safety limits
```
**Figure 5.** Optional device-to-server message sequence; implement this extension after local sensor testing.

### Optional network/topic topology
```mermaid
flowchart TD
 ESP[ESP32 device] -->|agri/field1/telemetry| Broker[MQTT broker - optional]
 UI[Node-RED dashboard] <-->|subscribe / publish| Broker
 ESP -->|local GPIO control| Pump[Relay and low-voltage pump]
```
**Figure 6.** Suggested MQTT topic topology for a future connected version.

## 10. Troubleshooting
| Symptom | Likely cause | Fix |
|---|---|---|
| Soil percentage always 0 or 100 | Dry/wet endpoints are not calibrated | Record ADC values in air-dry and fully wet soil; update SOIL_DRY and SOIL_WET. |\n| DHT returns nan | Wrong pin, loose wire, or missing pull-up | Use a DHT22 module or add a 4.7–10 kΩ DATA-to-VCC pull-up; verify library. |\n| Relay chatters | Threshold too close / noisy ADC | Keep hysteresis gap, average samples, check relay input polarity. |\n| Pump does not run | Supply/current rating mismatch or relay wiring error | Test pump and supply separately; check COM/NO and relay rating. |\n| ESP32 resets when pump starts | Pump noise or supply dip | Use separate pump supply, flyback protection for inductive DC load, star-ground only on low-voltage side. |\n

## 11. Practice exercises
### Easy (3)
- Print raw soil ADC readings.
- Change the sampling interval to five seconds.
- Keep pump OFF at startup.
### Medium (3)
- Add a three-sample moving average.
- Publish moisture and temperature over MQTT.
- Add a manual override command.
### Challenge (3)
- Add tank-empty protection with a float switch.
- Log daily irrigation duration.
- Design fail-safe sensor-disconnect behaviour.
Answer hints are in [`exercises/answer-hints.md`](exercises/answer-hints.md).

## 12. Viva / quiz questions with answers
1. **Q:** Why use a capacitive rather than exposed resistive soil probe?
   **A:** Capacitive probes reduce electrode corrosion, though calibration and sensor quality still matter.
2. **Q:** What does ADC1 mean on ESP32?
   **A:** ADC1 is the analog input group that remains usable with Wi-Fi; ADC2 has Wi-Fi resource conflicts on classic ESP32.
3. **Q:** Why GPIO34 for the analog sensor?
   **A:** It is an ADC1 input-only pin, suitable for analog reading.
4. **Q:** Why use hysteresis?
   **A:** It prevents rapid relay switching near one threshold.
5. **Q:** Why start with pump OFF?
   **A:** It is a safe default during reset or sensor startup.
6. **Q:** What does DHT22 measure?
   **A:** Air temperature and relative humidity.
7. **Q:** Why power the pump separately?
   **A:** Motors draw more current and create electrical noise than an ESP32 GPIO can supply.
8. **Q:** What is a relay COM/NO contact?
   **A:** COM is common; NO closes to COM when the relay is energized.
9. **Q:** Why calibrate soil moisture?
   **A:** ADC values depend on probe, soil, supply, installation and moisture conditions.
10. **Q:** What is a watchdog timeout in this project?
   **A:** A maximum pump run time that turns irrigation off even if a moisture threshold is not reached.

## 13. Extensions / future work
- Add MQTT telemetry and a Node-RED dashboard.
- Store time-series data in InfluxDB and visualise with Grafana.
- Add OTA firmware updates, device identity and secure credentials.
- Add calibration records, fault detection and power optimisation.

## 14. References
- Espressif ESP32 documentation: https://docs.espressif.com/projects/esp-idf/en/stable/esp32/
- Arduino-ESP32 documentation: https://docs.espressif.com/projects/arduino-esp32/en/latest/
- Consult the exact sensor manufacturer's datasheet before wiring.

## 15. License and author
MIT License. See [`LICENSE`](LICENSE).

**Author:** bpn80 — teaching repository for undergraduate EEE/ECE learners.

**Measurement note:** No performance benchmarks are claimed. Record results as **TBD** until measured on identified hardware and calibrated references.
