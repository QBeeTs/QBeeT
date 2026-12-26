#include "Backend.hpp"

bool Backend::ExecuteCommands(String Command, float Value, String SValue) {
    if (Command == "DevType") {
        return true;
    }
    else if (Command == "Init") {
        InitializeDevice(Value);
    }
    else {return false;}

    return true;}

bool Backend::InitializeDevice(float DeviceType) {
    if (DeviceType == 1 || DeviceType == 2 || DeviceType == 3 || DeviceType == 7 || DeviceType == 8) {
        Wire.end();
        Wire.begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
        Wire.setClock(400000); 
  }
/* Setting of the I2C interface to connect to devices */
    if (DeviceType == 0) {
        OnBoardIMU.begin(&M5.In_I2C, board);
        IMU.IMU = &OnBoardIMU;
        Dev = &IMU;
    }

    else if (DeviceType == 1) {
        Dac2Dev.Begin(&Wire);
        Dev = &Dac2Dev;
    }

    else if (DeviceType == 2) {
        VoltRead.Begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
        Dev = &VoltRead;
    }

    else if (DeviceType == 3) {
        Dac2Dev.Begin(&Wire);
        VoltRead.Begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
        PID.Begin(&Dac2Dev, &VoltRead);
        Dev = &PID;
    }

    else if (DeviceType == 5) {
        Wire.end();
        Wire.begin(M5.In_I2C.getSDA(), M5.In_I2C.getSCL());
        ProgPowerSupply.Begin(M5.In_I2C.getSDA(), M5.In_I2C.getSCL());
        Dev = &ProgPowerSupply;
    }

  else if (DEVICE_TYPE == 7) {
    Roller0.begin(&Wire, 0x64, M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL(), 400000);
    Roller1.begin(&Wire, 0x65, M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL(), 400000);
    MotorManager.Begin(&Roller0, &Roller1);
    Dev = &MotorManager;
  }
  else if (DEVICE_TYPE == 8) {
    ENV.Begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
    Dev = &ENV;
  }

  else if (DEVICE_TYPE == 9) {
    WM.Begin();
    Dev = &WM;
  }
  return true;
}