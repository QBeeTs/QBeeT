
#include <M5unified.h>
#include <Arduino.h>
#include "CommManager.hpp"
#include <esp_now.h>
#include <WiFi.h>

#include "UI/UI.hpp"
#include "UI/MMCoreS3.hpp"
#include "UI/MMSC2Plus.hpp"

/* Definition of devices -> To be declared outside the setup for maintain persistence */
#include "HW/Device.hpp"
#include "HW/IMU.hpp"
#include "HW/DAC2.hpp"
#include "HW/VoltMeter.hpp"
#include "HW/PIDCore.hpp"
#include "HW/GenericUART.hpp"
#include "HW/ENVSensor.hpp"
#include "HW/M5Unit-RollerI2C.hpp"
#include "HW/RollerI2CWrapper.hpp"
#include "HW/PPS.hpp"
#include "HW/WaterMeter.hpp"

/* Set to your screen resolution */
#define TFT_HOR_RES   320
#define TFT_VER_RES   240

esp_now_peer_info_t DBTInfo;
HardwareSerial PortCSerial(2);

/* Initialize the devices, those are empty classes that are initilized depending on the device */

Device *Dev;

m5::IMU_Class OnBoardIMU;
M5IMU IMU;
M5DAC2 Dac2Dev; // Initialize the M5Stack DAC2 module
VoltMeter VoltRead; // Initialize the M5Stack VMeter module
PIDCore PID;  // Initialize the PID Controller composed with DAC2 + VMeter
PPS ProgPowerSupply;
ENVSensor ENV;
UnitRollerI2C Roller0;  // Initialize RollerCAN motors
UnitRollerI2C Roller1;
RollerI2CWrapper MotorManager;
GenUART UARTPort;
WaterMeter WM;

/* Setting Up The UI & interaction classes */
UI *UserInterface;
MMCoreS3 MMCS3;
MMSC2Plus MMSC2;

/* Setting Up The Communication Class */
CommManager CM;

void On_ReceiveESPNOW(const esp_now_recv_info_t *info, const uint8_t *Message, int Size) {
  const uint8_t *MacAddress = info->src_addr;
  CM.ReceiveCommandESPNOW(MacAddress, Message, Size);
  CM.CMReceived = true;
}

void setup() {
/* Initial configuration of the microcontroller */
  auto cfg = M5.config();
  M5.begin(cfg);
  
  auto imu_type = M5.Imu.getType();
  m5::board_t board = M5.getBoard();

  /* Initial configuration of the micronctroller GUI */
  if (board ==m5::board_t::board_M5StackCoreS3SE) {
    UserInterface = &MMCS3;
  }
  else if (board ==m5::board_t::board_M5StickCPlus2) {
    Wire1.end();
    MMSC2.Begin(&Wire1);
    UserInterface = &MMSC2;
  }

  /* Selection and configuration of the Communication interface */
  UserInterface->StartInterface(DEVICE_TYPE, MUTE);

  if (DEVICE_TYPE == 1 || DEVICE_TYPE == 2 || DEVICE_TYPE == 3 || DEVICE_TYPE == 7 || DEVICE_TYPE == 8) {
    Wire.end();
    Wire.begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
    Wire.setClock(400000); 
  }
/* Setting of the I2C interface to connect to devices */
  if (DEVICE_TYPE == 0) {
    OnBoardIMU.begin(&M5.In_I2C, board);
    IMU.IMU = &OnBoardIMU;
    Dev = &IMU;
  }

  else if (DEVICE_TYPE == 1) {
    Dac2Dev.Begin(&Wire);
    Dev = &Dac2Dev;
  }

  else if (DEVICE_TYPE == 2) {
    VoltRead.Begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
    Dev = &VoltRead;
  }

  else if (DEVICE_TYPE == 3) {
    Dac2Dev.Begin(&Wire);
    VoltRead.Begin(M5.Ex_I2C.getSDA(), M5.Ex_I2C.getSCL());
    PID.Begin(&Dac2Dev, &VoltRead);
    Dev = &PID;
  }

  else if (DEVICE_TYPE == 4) {
    PortCSerial.begin(9600, SERIAL_8N1, 18, 17);
    UARTPort.Begin(&PortCSerial);
    Dev = &UARTPort;
  }

  else if (DEVICE_TYPE == 5) {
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

  if ((UserInterface->CommIndex) == 1) {
    WiFi.mode(WIFI_STA);
    WiFi.STA.begin();
    if (esp_now_init() != ESP_OK) {return;}
    ((UI*)UserInterface)->MACAddress = WiFi.STA.macAddress();
    UserInterface->QHiveMenu("None", "None", "None");
    esp_now_register_recv_cb(On_ReceiveESPNOW);
    CM.ESPEnable = true;
  }
  else if ((UserInterface->CommIndex) == 2) {
    UserInterface->SerialMenu("None", "None", "None");
    Serial.begin(115200);
    Serial.setTimeout(0.1);
    Serial.flush();
    CM.SerialEnable = true;
  }
}

void loop() {
  if ((UserInterface->CommIndex) == 2) {
    CM.ReceiveCommandSerial();
    CM.CMReceived = true;
    //UserInterface->SerialMenu("Serial", CM.Command, String(CM.Value));
    //CM.SendReply();
  }
  char macStr[18];
  if (CM.CMReceived == true){
    if (CM.ESPEnable==true) {snprintf(macStr, sizeof(macStr), "%02X:%02X:%02X:%02X:%02X:%02X",
        CM.QCBMACAddr[0], CM.QCBMACAddr[1], CM.QCBMACAddr[2], CM.QCBMACAddr[3], CM.QCBMACAddr[4], CM.QCBMACAddr[5]);}

    if(CM.Command != "RegQBT" && CM.Command != "StartPID") {
      Dev->CommandExec(CM.Command, CM.Value);
      strcpy(CM.ESPNOWReply.Command, Dev->ReplyCommand);
      CM.ESPNOWReply.Value = Dev->ReplyValue;
      CM.ESPNOWReply.Err = false;
  }
  else if(CM.Command == "StartPID") {
    strcpy(Dev->ReplyCommand, "StartPID");
    strcpy(CM.ESPNOWReply.Command, Dev->ReplyCommand);
    CM.ESPNOWReply.Value = 1.0;
    CM.ESPNOWReply.Err = false;
    CM.ReplyBackESPNOW(CM.QCBMACAddr, CM.ESPNOWReply, sizeof(CM.ESPNOWReply));
    if (VERBOSE==1){UserInterface->DisplayParameters(macStr, "StartPID", String(1.0));}
    Dev->CommandExec(CM.Command, CM.Value);
    CM.Command = "StopPID";
  }
  else {
    strcpy(CM.ESPNOWReply.Command, "RegQBT");
    memcpy(DBTInfo.peer_addr, CM.QCBMACAddr, 6);
    DBTInfo.channel = 0;  
    DBTInfo.encrypt = false;
    if (esp_now_add_peer(&DBTInfo) != ESP_OK) {CM.ESPNOWReply.Value = 0.0;}
    else {
    CM.ESPNOWReply.Value = 1.0;
    CM.ESPNOWReply.Err = false;}
  }
  if (CM.ESPEnable==true && VERBOSE==1) {UserInterface->DisplayParameters(macStr, CM.Command, String(CM.ESPNOWReply.Value));}
  CM.ReplyBackESPNOW(CM.QCBMACAddr, CM.ESPNOWReply, sizeof(CM.ESPNOWReply));
  CM.CMReceived = false;
  }
}
