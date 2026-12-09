#ifndef __WaterMeter_H
#define __WaterMeter_H

#include "Arduino.h"
#include <M5unified.h>
#include "Device.hpp"

#define INPUT_PIN 36
#define PUMP_PIN  26

class WaterMeter: public Device {
    public:
      void Begin();
      
      /**
       * @brief Gets the ADC value for the moisture sensor (from 0 to 4095)
       *
       * This function gets the ADC value for the moisture sensor (from 0 to 4095)
       *  
       * @return Int value of the ADC reading
       */ 
      int DetectWaterRaw();
      
      /**
       * @brief Gets the normalized moisture value from the sensor (from 0 to 1.0)
       *
       * This function gets moisture value from the sensor (from 0.0 to 1.0)
       *  
       * @return float value of normalized moisture.
       */ 
      float DetectWater();

      /**
       * @brief Enables the water flow from the unit pump.
       *
       * This function enables the water flow from the unit pump
       * 
       * @param Status boolean parameter that enables the pump
       *  
       * @return no return
       */ 
      void WaterFlowEnable(bool Status);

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
