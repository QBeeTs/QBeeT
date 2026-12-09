# Device Type 4: ENV Sensor -
This QBeeT configuration is envisioned to provide reading of temperature humidity and atmospheric pressure for laboratory application. The supported units are M5-ENV III and M5-ENV IV units. The achievable accuracies are for temperature ±0.2℃, humidity ±1.8%RH and
pressure ±0.12 hPa.


## Assembly Guide
To assemble the device the first step is to assemble the CoreS3. It is advisable indeed to stack below the core a Battery Bottom3 to charge the device. Also the M5stick Plus 2 support this unit. The ENV unit needs to be plugged in the Port A of those microcontrollers.

![ENVPhoto](img/ENVPhoto.png)

To flash the firmware, you need to have installed Visual Studio Code with the C++ and PlatformIO extension. Then:
1) Clone the QBeeT repository locally
2) Open the project via PlatformIO and let platformIO download the dependecies
3) Open the Platformio.ini file and make sure that DEVICE_TYPE is set to 8.
4) Change the project environment to ensure it is the one of the CoreS3 (Soon also the M5Stck Plus2 will be supported)
5) Connect the device via USB, build & upload
