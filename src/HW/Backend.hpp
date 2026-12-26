#ifndef __Backend_H
#define __Backend_H

#include "Device.hpp"
#include "IMU.hpp"
#include "DAC2.hpp"
#include "VoltMeter.hpp"
#include "PIDCore.hpp"
#include "HW/GenericUART.hpp"
#include "HW/ENVSensor.hpp"
#include "HW/M5Unit-RollerI2C.hpp"
#include "HW/RollerI2CWrapper.hpp"
#include "HW/PPS.hpp"
#include "HW/WaterMeter.hpp"

#include <M5unified.h>
#include <Arduino.h>


class Backend {
    public:
        Device *Dev;
        m5::board_t board;
        m5::I2C_Class I2CInterface;
        HardwareSerial *PortC;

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

        bool IsDevice = false;
        bool IsDisplay = false;
        bool IsPhysKnob = false;

        bool HasDisplay = false;
        bool HasPhysKnob = false;

        bool InitializeDevice(float DeviceType);
        bool InitInterface(int DeviceType);

        /**
         * @brief Command executing routine.
         *
         * This function roll through the available commands and execute the desired one.
         *
         * @param Command The command that needs to be executed.
         * 
         * @param Value The float value associated to the command.
         * 
         * @return True if the command was successfully executed, false otherwise.
         *
         */ 
        bool ExecuteCommands(String Command, float Value, String SValue);
};


#endif