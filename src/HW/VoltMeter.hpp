#ifndef __VoltMeter_H
#define __VoltMeter_H

#include "M5_ADS1115.h"
#include "Device.hpp"

#define M5_UNIT_VMETER_I2C_ADDR             0x49
#define M5_UNIT_VMETER_EEPROM_I2C_ADDR      0x53
#define M5_UNIT_VMETER_PRESSURE_COEFFICIENT 0.015918958F

class VoltMeter: public Device{
    public:
        ADS1115 Vmeter;

        float resolution         = 0.0;
        float calibration_factor = 0.0;


        /**
         * @brief Initializes the VMeter unit (U087, containing an ADS1115) object with I2C communication settings.
         *
         * This function create a public pointer to the TwoWire connection used to communicate with 
         * the unit and verify if connected.
         *
         * @param SDA SDA pin number for I2C
         * 
         * @param SCL SCL pin number for I2C
         * 
         * @return True if the initialization was successful and the device is responsive,
         *         false otherwise.
         *
         * @note For the moment the TwoWire object is created within the initialization of the device and 
         * pointed to. Nonetheless, in future iteractions of the project, this will be replaced by a dynamical
         * way to connect to those units (offering much larger flexibility).
         */
        bool Begin(int SDA, int SCL);
        
        /**
         * @brief Reads the voltage from the VMeter.
         *
         * This function reads the voltage from the VMeter.
         * 
         * @return the float value of the voltage.
         */        
        float ReadVoltage();
        
        /**
         * @brief Set the sampling rate of the device.
         *
         * This function sets the sampling rate of the device. The allowed values are 8, 16, 32, 64, 128, 250, 475, 860 Hz.
         * 
         * @param Sampling Float value of the sampling rate
         * 
         * @return True if it is set to an appropriate sample rate, otherwise false
         */        
        bool SetRate(float Sampling);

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
        bool CommandExec(String Command, float Value) override;
};


#endif