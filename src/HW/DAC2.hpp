#ifndef __DAC2_H
#define __DAC2_H

/*  
 *  This class embeds the functions to operate the M5Stack DAC2 (U012-B, that contains GP8413 unit).
 */

#include <Wire.h>
#include <M5Unified.hpp>
#include "Device.hpp"
#define GP8413_ADDRESS 0x59

//#define SDA_PIN 22 // if reversed uncomment
//#define SCL_PIN 21 // if reversed uncomment

// Register definitions

#define GP8413_REG_CONFIG 0x01
#define GP8413_REG_CH0 0x02
#define GP8413_REG_CH1 0x04
#define GP8413_REG_STORE 0x06

// Configuration values

#define OUTPUT_RANGE_5V 0x00
#define OUTPUT_RANGE_10V 0x01


class M5DAC2: public Device {
    public:
        TwoWire* I2CWire;   // Define a pointer to an I2C connection to communicate to the unit

        /**
         * @brief Initializes the DAC2 object with I2C communication settings.
         *
         * This function create a public pointer to the TwoWire connection used to communicate with 
         * the unit and verify if connected.
         *
         * @param Wire Pointer to a TwoWire object used for I2C communication.
         * 
         * @return True if the initialization was successful and the device is responsive,
         *         false otherwise.
         *
         * @note For the moment the TwoWire object is created within the initialization of the device and 
         * pointed to. Nonetheless, in future iteractions of the project, this will be replaced by a dynamical
         * way to connect to those units (offering much larger flexibility).
         */
        bool Begin(TwoWire* Wire);

        /**
         * @brief Verifies if the unit is connected.
         *
         * This function pings the units and verifies whether or not it receives a reply. It is used to verify 
         * that the unit is connected.
         *
         * @return True if the unit is connected, false otherwise.
         */
        bool IsConnected();

        /**
         * @brief Sets the output voltage range of the units.
         *
         * This function Sets the output voltage range of the units. Only two options are available (5V or 10V).
         *
         * @param range Unsigned integer indicating the range of the device (still not fully clear how it works ??).
         * 
         * @return True if the initialization was successful and the device is responsive,
         *         false otherwise.
         *
         * @note For the moment this function needs further investigations and it seems to work only in the 5V mode.
         */        
        bool SetOutputRange(uint8_t range);

        /**
         * @brief Sets the output voltage of the unit.
         *
         * This function Sets the output voltage of the units. This voltage is limited by the output voltage range. In 
         * this function the voltage value is calculated from the DAC value is set.
         *
         * @param millivolts The voltage in millivolts that you want to set on the unit.
         * 
         * @param channel The channel where to set the voltage. Only two channels are available on the unit (0, 1).
         * 
         * @return True if the initialization was successful and the device is responsive,
         *         false otherwise.
         *
         */   
        bool SetVoltage(uint16_t millivolts, uint8_t channel);

        /**
         * @brief Sets the DAC level of the unit.
         *
         * This function sets the DAC level of the units.
         *
         * @param value The DAC level (in integer units) that you want to set on the unit.
         * 
         * @param channel The channel where to set the voltage. Only two channels are available on the unit (0, 1).
         * 
         * @return True if the initialization was successful and the device is responsive,
         *         false otherwise.
         *
         */  
        bool SetDACValue(uint16_t value, uint8_t channel);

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