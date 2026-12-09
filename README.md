# QBeeT

## Introduction
The QBeeT is the fundamental building block of the QHive. The QBeeTs are a set of microcontrollers that could interconnect via the QComB and execute specific functions (e.g. a PID feedback loop) depending on the units that are attached to it. 

## Repository structure
The totality of the code of QBeeT is found in the folder \src. Here the \main.cpp run the initial setup of the device and the internal loop is accounted only in case of serial connection (not implemented/tested yet). In \src\HW there are all the individual driver for the different configuration. The presence of a file in this folder does not imply that that is completely implemented. For fully-fledge application ready configuration always refer to the documentation.

## Getting started
This framework it has been built to speed up the depolyment of hardware for physics experiments. In this sense the level of interaction you will need to have at this level is really minimal. 
The prerequirement for this project to be flashed into the microcontrol correctly is to have an up-to-date version of Visual Studio Code installed with C++ and PlatformIO plugins.
For the end user, the only file to interact with is platformio.ini. In this file you will find the general variable necessary to compile the project. The important build flags to change is the DEVICE_TYPE flag that determine the hardware you are going to attach to the M5stack microcontroller. 

## Project status
Many different configurations have been envisioned of this device. To summarize the options you find a below a table with supported configuration, the necessary extra equipment and the link to the dedicated documentation.

| Device Type | Controller | Units | Description | Link to Docs | Full implementation | 
|-------------|-----------|----------|-------------|--------------|---------------------|
| Test Device (0) |   M5Stack CoreS3, M5StickC-Plus2 | None | A configuration to test the communication protocol | Link | &#x2705; | 
| DAC2 (1) | M5Stack CoreS3, M5StickC-Plus2 | DAC2 unit (GB814) | A fast, stable and decentralized low current voltage source for scientific intrumentation | [Link](./docs/DAC2.md) | &#x2705; |
| Voltmeter (2) | M5Stack CoreS3, M5StickC-Plus2 | VMeter unit (ADS1115) | A fast acquisition system for voltage signal in the lab | [Link](./docs/VMeter.md) | &#x2705; |
| DAQ/PID Controller (3) | M5Stack CoreS3, M5StickC-Plus2 | GroveHub + VMeter unit + DAC2 | A reconfigurable Voltage I/O device with stabilization functions | [Link](./docs/PIDController.md) | &#x2705; |
| Generic UART Bus (4) | M5Stack CoreS3 | Grove Cable + ELLBus | A bridge for UART devices | [Link](./docs/GenUART.md) | &#x274c; |
| Programmable Power Supply (5) | M5Stack CoreS3 | Module PPS | A Programmable Power Supply for the lab | [Link](./docs/PPS.md) | &#x2705; |
| Dual Motor Control (7) | M5Stack CoreS3 | GroveHub + RollerCAN x2 | A dual motor control for optics positioning | [Link](./docs/RollerCAN.md) | &#x2705; |
| ENV Sensor (8) | M5Stack CoreS3, M5StickC-Plus2 | ENV IV Sensor | A Logging system for temperature | [Link](./docs/ENV.md) | &#x2705; |
| Watering system (8) | M5Stack CoreS3 | Grove Cable + Watering unit | A system to control soil moisture | [Link](./docs/Watering.md) | &#x274c; |