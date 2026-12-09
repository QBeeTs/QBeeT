#ifndef __GENUART_H
#define __GENUART_H

#include <Wire.h>
#include "Device.hpp"

class GenUART: public Device {
    public:
        HardwareSerial *SerialPort; // Pointer to the serial port of Port C
        
        char CommandArray[20]; // Local storage for the command... to be checked if necessary

         /**
         * @brief Initializes the UART communication via Port C
         *
         * This function initialiye the UART port.
         *
         * @param Serial Pointer to the hardware serial port of Port C
         * 
         * @return True if the initialization was successful and the device is responsive,
         *         false otherwise.
         *
         */
        bool Begin(HardwareSerial *Serial);

        /**
         * @brief Command executing routine.
         *
         * This function forward the UART command to the device connected to Port C.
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