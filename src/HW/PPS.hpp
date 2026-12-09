#ifndef __PPS_H
#define __PPS_H

#include <Wire.h>
#include "Device.hpp"
#include "M5ModulePPS.h"

class PPS: public Device {
    public:
        TwoWire* I2CWire; // This refer to the internal I2C, not the standard PortA one...
        M5ModulePPS pps;
        float VLimit = 5.0; // Class definition of the voltage limit
        float CurrLimit = 5.0; // Class definition of the current limit
        

        /**
         * @brief Initializes the PPS unit object with I2C communication settings.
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
         * @brief Set the upper limit for the PPS Current
         *
         * This function sets the upper limit for the PPS Current. This is set by default to 5 A. 
         * If an higher current will be applied then the current will not be applied 
         * 
         * @param Current Float value of the upper limit of the current
         *  
         * @return True in any case
         */ 
        bool SetCurrLimit(float Current);

        /**
         * @brief Set the upper limit for the PPS Voltage
         *
         * This function sets the upper limit for the PPS Voltage. This is set by default to 5 V. 
         * If an higher voltage will be applied then the voltage will not be applied 
         * 
         * @param Voltage Float value of the upper limit of the voltage
         *  
         * @return True in any case
         */ 
        bool SetVLimit(float Voltage);

        /**
         * @brief Set the Current for the PPS Unit
         *
         * This function sets the current of the PPS unit.  
         * If an higher current that the defined limit is applied then the current will stick to the prior value. 
         * 
         * @param Current Float value of the current
         *  
         * @return False if the current is above the limit, true otherwise.
         */ 
        bool SetCurrent(float Current);
        
        /**
         * @brief Set the Voltage for the PPS Unit
         *
         * This function sets the Voltage of the PPS unit.  
         * If an higher voltage that the defined limit is applied then the voltage will stick to the prior value. 
         * 
         * @param Voltage Float value of the voltage
         *  
         * @return False if the voltage is above the limit, true otherwise.
         */ 
        bool SetVoltage(float Voltage);
        
        /**
         * @brief Enables or disables the PPS the power supply.
         *
         * This function enables or disables the PPS the power supply.
         *          * 
         * @param Enable Float value for setting the state of the PPS. If it is 0.0, it disables. If 1.0, it enables.
         *  
         * @return True in any case.
         */ 
        bool SetEnable(float Enable);

        /**
         * @brief Get the current of the PPS unit
         *
         * This function returns the value of current flowing from the PPS unit.
         * 
         * @return The float value of the current flowing from the device
         */         
        float GetCurrent();
        
        /**
         * @brief Get the voltage of the PPS unit
         *
         * This function returns the value of voltage applied by the PPS unit.
         * 
         * @return The float value of voltage applied by the device
         */ 
        float GetVoltage();
        
        /**
         * @brief Get the enable state of the PPS unit
         *
         * This function returns the enable state the PPS unit.
         * 
         * @return 1.0 if the PPS is enabled, 0.0 otherwise.
         */ 
        float GetEnable();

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