#ifndef __ENVPRO_H
#define __ENVPRO_H

#include "Device.hpp"
#include <M5UnitENV.h>

/*  
 *  This class embeds the functions to operate the M5Stack ENV Sensor IV (U001-D, that contains SHT40 and BMP280 units).
 */

class ENVSensor: public Device {
    public:
        SHT4X sht4;
        BMP280 bmp;

        /**
         * @brief Initializes the ENVSensor object with I2C communication settings.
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
         * @brief Gets a temperature value from the ENV Sensor
         *
         * This function gets a temperature value from the ENV Sensor
         *
         * @return the float value of temperature
         */
        float GetTemperature();
        
        /**
         * @brief Gets the average temperature value over a certain amount of measurements from the ENV Sensor
         *
         * This function gets the average temperature value from the ENV Sensor
         *
         * @return the float value of mean temperature
         */
        float GetTemperatureMean(int Sample);
        
        /**
         * @brief Gets a pressure value from the ENV Sensor
         *
         * This function Gets a pressure value from the ENV Sensor
         *
         * @return the float value of pressure
         */
        float GetPressure();
        
        /**
         * @brief Gets the average pressure value over a certain amount of measurements from the ENV Sensor
         *
         * This function gets the average pressure value from the ENV Sensor
         *
         * @return the float value of mean pressure
         */
        float GetPressureMean(int Sample);
        
        /**
         * @brief Gets a humidity value from the ENV Sensor
         *
         * This function Gets a humidity value from the ENV Sensor
         *
         * @return the float value of humidity
         */
        float GetHumidity();
        
        /**
         * @brief Gets the average humidity value over a certain amount of measurements from the ENV Sensor
         *
         * This function gets the average humidity value from the ENV Sensor
         *
         * @return the float value of mean humidity
         */
        float GetHumidityMean(int Sample);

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