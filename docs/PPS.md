# Device Type 4: Programmable Power Supply (PPS) -

This QBeeT configuration is envisioned to provide fast, stable and decentralized power supply for scientific intrumentation. In a practical sense, this device is composed by two components, an M5Stack CoreS3 and a M5stack PPS 13.2 Module. The performances of this module will depends on the power supply used to supply the module. It can reach up to 100W (peak 150W) for current and voltage output, with an output range of 0.5 ~ 30V / 0 ~ 5A and readback accuracy of ±30mV / ±5mA.

## Assembly Guide
To assemble the device the first step is to assemble the CoreS3. The M5Stack PPS 13.2 module is stacked below the Core. It is advisable to stack below the core a Battery Bottom3 to charge the device. An appropriate power supply is needed to supply the PPS module.

![DAC2Photo](img/PPSPhoto.png)

To flash the firmware, you need to have installed Visual Studio Code with the C++ and PlatformIO extension. Then:
1) Clone the QBeeT repository locally
2) Open the project via PlatformIO and let platformIO download the dependecies
3) Open the Platformio.ini file and make sure that DEVICE_TYPE is set to 5.
4) Change the project environment to ensure it is the one of the CoreS3 (Soon also the M5Stck Plus2 will be supported)
5) Connect the device via USB, build & upload
