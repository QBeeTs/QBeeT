# Device Type 2: DAC2 - Reconfigurable Digital-to-Analog converter
This QBeeT configuration is envisioned to provide fast, stable and decentralized low current voltage source for scientific intrumentation. In a practical sense, this device is composed by two components, an M5Stack CoreS3 and a M5stack DAC2 unit. DAC2 Unit could provide from 0 to 10 V in two independent and isolated channels with 15-bits resolution and a deviation from the desired voltage of 0.2%.

## Assembly Guide
To assemble the device the first step is to assemble the CoreS3. It is advisable indeed to stack below the core a Battery Bottom3 to charge the device. You need to connect the DAC2 unit into the Port A (usually red port on the side of the CoreS3) via a Grove Cable. The final result is shown in the figure below. 

![DAC2Photo](img/DAC2Photo.png)

To flash the firmware, you need to have installed Visual Studio Code with the C++ and PlatformIO extension. Then:
1) Clone the QBeeT repository locally
2) Open the project via PlatformIO and let platformIO download the dependecies
3) Open the Platformio.ini file and make sure that DEVICE_TYPE is set to 1.
4) Change the project environment to ensure it is the one of the CoreS3 (Soon also the M5Stck Plus2 will be supported)
5) Connect the device via USB, build & upload
