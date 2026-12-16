# Battery Management System (BMS) — STM32

A simulation-based Battery Management System developed using an **STM32 Blue Pill (STM32F103C8T6)** and **Wokwi**.

The project monitors simulated battery parameters, estimates the State of Charge (SoC), and implements protection mechanisms against abnormal operating conditions.

## Project Overview

This project demonstrates the fundamentals of embedded battery monitoring and protection using STM32 and analog inputs.

Three potentiometers simulate battery sensors, allowing interactive adjustment of voltage, current, and temperature.

## Hardware and Tools

- **Microcontroller:** STM32 Blue Pill (STM32F103C8T6)
- **Simulation Platform:** Wokwi
- **Programming Language:** C/C++ (Arduino framework)
- **Analog Inputs:** A0, A1, A2
- **Serial Communication:** UART (115200 baud)

## System Architecture

| Component | STM32 Pin | Function |
|---|---|---|
| Potentiometer 1 | A0 | Battery voltage simulation |
| Potentiometer 2 | A1 | Battery current simulation |
| Potentiometer 3 | A2 | Battery temperature simulation |
| Status LED | PC13 | System status indication |


The following diagram illustrates the architecture and monitoring workflow of the simulated Battery Management System.

```mermaid
flowchart TD
    A["Voltage Simulation<br/>Potentiometer 1"] --> D["STM32 Blue Pill"]
    B["Current Simulation<br/>Potentiometer 2"] --> D
    C["Temperature Simulation<br/>Potentiometer 3"] --> D

    D --> E["Analog Data Acquisition<br/>ADC: PA0, PA1, PA2"]
    E --> F["Monitoring and Processing"]

    F --> G["State of Charge Estimation"]
    F --> H["Protection Logic"]

    H --> I{"Abnormal Condition?"}
    I -->|Yes| J["WARNING"]
    I -->|No| K["NORMAL"]

    J --> L["Status LED"]
    K --> L

    J --> M["Serial Monitor"]
    K --> M
```


## Main Features

- Real-time monitoring of simulated battery voltage.
- Battery current and temperature monitoring.
- Voltage-based State of Charge (SoC) estimation.
- Overvoltage protection.
- Undervoltage protection.
- Overcurrent protection.
- Overtemperature protection.
- Serial Monitor displaying measurements and system status.

## Simulation Ranges and Protection Thresholds

| Parameter | Simulation Range | Protection Threshold |
|---|---:|---:|
| Voltage | 8–13 V | Below 9 V / Above 12.6 V |
| Current | 0–8 A | Above 5 A |
| Temperature | 20–80 °C | Above 60 °C |

## Protection Testing Results

All four protection conditions were successfully triggered during simulation.

| Test | Measured Value | Expected Status | Result |
|---|---:|---|---|
| Overvoltage | 12.79 V | WARNING | PASS |
| Undervoltage | 8.98 V | WARNING | PASS |
| Overcurrent | 5.15 A | WARNING | PASS |
| Overtemperature | 60.41 °C | WARNING | PASS |

## Repository Structure

```text
Battery-Management-System/
├── wokwi-stm32-blue-pill.ino
├── diagram.json
├── README.md
└── images/
    ├── bms_simulation_overview.png
    └── bms_warning_test.png
```

## How to Run

1. Open the project in [Wokwi](https://wokwi.com/).
2. Create or open an STM32 Blue Pill simulation.
3. Add the firmware and circuit configuration files.
4. Start the simulation.
5. Adjust the three potentiometers to simulate battery operating conditions.
6. Monitor the measurements and protection status through the Serial Monitor.

## Important Note

This is an educational simulation. Potentiometers are used to generate simulated sensor values. The project has not been validated with a physical battery pack or real battery sensors.

The SoC calculation is a simplified voltage-based estimate and is not a calibrated battery fuel-gauge algorithm.


## Future Improvements

Potential future developments include:

- Integration of real voltage, current, and temperature sensors.
- Implementation of a more accurate State of Charge (SoC) estimation algorithm.
- Battery State of Health (SoH) monitoring.
- CAN bus communication for integration with other embedded systems.
- Data logging and graphical monitoring interface.
- Cell balancing and advanced battery protection strategies.



## Author

**Mohamed Raslen Chebbi**

Mechatronics Engineering | Embedded Systems | Robotics | AI

[GitHub](https://github.com/mohamedraslenchebbi-source)
