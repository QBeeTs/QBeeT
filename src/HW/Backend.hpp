#ifndef __Backend_H
#define __Backend_H

#include "Device.hpp"
#include <M5unified.h>

class Backend {
    public:
        Device Dev;
        m5::board_t board;
        m5::I2C_Class I2CInterface;

        bool IsDevice = false;
        bool IsDisplay = false;
        bool IsPhysKnob = false;

        bool HasDisplay = false;
        bool HasPhysKnob = false;

        bool InitializeDevice();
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