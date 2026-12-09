#ifndef __IMU_H
#define __IMU_H

#include "Device.hpp"
#include <M5unified.h>



class M5IMU: public Device {
    public:
        //auto imu_type = M5.Imu.getType();
        float Data[3];
        m5::IMU_Class* IMU;

        //bool Begin();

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