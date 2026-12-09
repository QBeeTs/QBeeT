# Device Type 9: Watering unit

This QBeeT configuration is envisioned to the Watering unit for irrigation and soil monitoring. In a practical sense, this device is composed by two components: an M5Stack CoreS3 is connected (via port B) to an M5Stack watering unit (U101). 

## Assembly Guide
To assemble the device the first step is to assemble the CoreS3. It is advisable indeed to stack below the core a Battery Bottom3 to charge the device

To flash the firmware, you need to have installed Visual Studio Code with the C++ and PlatformIO extension. Then:
1) Clone the QBeeT repository locally
2) Open the project via PlatformIO and let platformIO download the dependecies
3) Open the Platformio.ini file and make sure that DEVICE_TYPE is set to 2.
4) Change the project environment to ensure it is the one of the CoreS3 (Soon also the M5Stck Plus2 will be supported)
5) Connect the device via USB, build & upload