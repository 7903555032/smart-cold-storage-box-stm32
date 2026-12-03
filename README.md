# Smart Storage Box

An STM32-based embedded system designed for intelligent storage monitoring, environmental sensing, temperature control and safety monitoring.

## Project Overview

The Smart Storage Box is an embedded hardware and firmware project built around the **STM32F411RE (ARM Cortex-M4)** microcontroller.

The system integrates environmental sensors, temperature sensing, a real-time clock, a display interface and output control to monitor and manage storage conditions.

## Hardware Platform

| Component | Purpose |
|---|---|
| STM32F411RE | Main microcontroller |
| SHT31 | Temperature and humidity sensing |
| DS3231 | Real-time clock |
| ADXL345 | Acceleration, tilt and shock monitoring |
| SSD1306 OLED | User interface and sensor display |
| NTC thermistors | Temperature monitoring |
| Peltier TEC1-12706 | Thermoelectric temperature control |
| Fans | Thermal management |
| Battery monitoring circuit | Battery voltage monitoring |

## Key Features

- Real-time temperature and humidity monitoring
- RTC-based timekeeping
- OLED-based user interface
- Temperature control using a Peltier module and fans
- NTC-based temperature monitoring
- Accelerometer-based tilt and shock detection
- Alarm subsystem with buzzer notification
- Battery voltage monitoring
- Modular embedded firmware architecture

*Feature completion and validation status should be updated as testing progresses.*

## Firmware Architecture

The firmware is developed in Embedded C using STM32CubeIDE and STM32 HAL.

Main firmware areas include:

- Sensor interfacing using I2C
- GPIO-based peripheral control
- ADC-based sensor acquisition
- Application state management
- Temperature control logic
- Alarm and safety management
- OLED display management

## Development Tools

- STM32CubeIDE
- STM32CubeMX
- STM32 HAL
- Embedded C
- Git and GitHub

## Repository Structure

```text
Smart-Storage-Box/
│
├── Firmware/
│   ├── Core/
│   ├── Drivers/
│   └── Smart_Storage_Box.ioc
│
├── Hardware/
│   ├── Schematic/
│   ├── PCB/
│   ├── BOM/
│   └── Datasheets/
│
├── Documentation/
│   ├── Project_Report.pdf
│   ├── Testing/
│   └── Design_Documents/
│
├── Images/
│   ├── Prototype/
│   ├── PCB/
│   └── Screenshots/
│
├── Resources/
├── .gitignore
└── README.md
```

## Getting Started

### Requirements

- STM32CubeIDE
- STM32F411RE development board
- Required sensors and peripheral hardware

### Build Instructions

1. Clone this repository.
2. Open STM32CubeIDE.
3. Import the firmware project into the workspace.
4. Verify the target MCU and peripheral configuration.
5. Build the project.
6. Connect the STM32 board and flash the firmware.

Hardware connections and configuration details will be documented in the Hardware and Documentation directories.

## Project Documentation

Refer to the `Documentation/` directory for:

- Project report
- System architecture
- Hardware documentation
- Testing records
- Design references

## Project Status

**Development and integration in progress.**

Individual subsystems are being integrated and validated on the STM32F411RE platform. Features will be marked as verified after hardware testing.

## Future Improvements

- Complete and validate the alarm subsystem
- Improve sensor fault detection and system reliability
- Optimize temperature control
- Improve firmware modularity
- Expand hardware validation and testing
- Add further system-level diagnostics

## Author

**Rohit Kumar**  
B.Tech – Electronics and Communication Engineering  
Embedded Systems

---

*This repository documents the hardware, firmware, testing and development of the Smart Storage Box project.*
