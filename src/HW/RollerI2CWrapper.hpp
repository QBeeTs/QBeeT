#ifndef __RollerI2CWrapper_H
#define __RollerI2CWrapper_H

#include "Arduino.h"
#include <M5unified.h>
#include "Device.hpp"
#include "M5Unit-RollerI2C.hpp"

class RollerI2CWrapper: public Device {
    public:
      UnitRollerI2C *Motor0, *Motor1;

      /**
       * @brief Initializes the Dual motor controller by allocating pointers to two Roller units.
       * 
       * This function allocates two pointers to the two Roller units.
       * 
       * @param Roller0 Pointer to a Roller0 motor object used in the controller. By default we use 0x64 as I2C address.
       * 
       * @param Roller1 Pointer to a Roller1 motor object used in the controller. By default we use 0x65 as I2C address.
       * 
       * @return No return
       */
      void Begin(UnitRollerI2C *Roller0, UnitRollerI2C *Roller1);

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
