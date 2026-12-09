#include "IMU.hpp"
#include <Arduino.h>

bool M5IMU::CommandExec(String Command, float Value) {
    ReplyValue = Value;
    if (Command == "GetAccX") {
        IMU -> getAccel(&Data[0], &Data[1], &Data[2]);
        ReplyValue = Data[0];
        strcpy(ReplyCommand, "GetAccX");
    }
    else if (Command == "GetAccY") {
        IMU -> getAccel(&Data[0], &Data[1], &Data[2]);
        ReplyValue = Data[1];
        strcpy(ReplyCommand, "GetAccY");
    }
    else if (Command == "GetAccZ") {
        IMU -> getAccel(&Data[0], &Data[1], &Data[2]);
        ReplyValue = Data[2];
        strcpy(ReplyCommand, "GetAccZ");    
    }
    if (Command == "GetGyroX") {
        IMU -> getGyro(&Data[0], &Data[1], &Data[2]);
        ReplyValue = Data[0];
        strcpy(ReplyCommand, "GetGyroX");
    }
    else if (Command == "GetGyroY") {
        IMU -> getGyro(&Data[0], &Data[1], &Data[2]);
        ReplyValue = Data[1];
        strcpy(ReplyCommand, "GetGyroY");
    }
    else if (Command == "GetGyroZ") {
        IMU -> getGyro(&Data[0], &Data[1], &Data[2]);
        ReplyValue = Data[2];
        strcpy(ReplyCommand, "GetGyroZ");
    }
        
    else {return false;}
    
    return true;
}
