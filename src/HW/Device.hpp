#ifndef __Device_H
#define __Device_H
#include <Arduino.h>


class Device {
    public:
        float ReplyValue;
        char ReplyCommand [30];
        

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
        virtual bool CommandExec(String Command, float Value) {return false;};
};

#endif