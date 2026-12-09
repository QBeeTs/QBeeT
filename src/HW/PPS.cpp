#include "PPS.hpp"

bool PPS::Begin(int SDA, int SCL) {
    while (!pps.begin(&Wire, SDA, SCL, MODULE_POWER_ADDR, 400000U)) {delay(100);}
    return true;
}

bool PPS::SetCurrLimit(float Current) {
    CurrLimit = Current;
    return true;
}
bool PPS::SetVLimit(float Voltage) {
    VLimit = Voltage;
    return true;
}

bool PPS::SetCurrent(float Current) {
    if (Current < CurrLimit) {    
        pps.setOutputCurrent(Current);
        return true;
    }
    else {return false;}
}

bool PPS::SetVoltage(float Voltage) {
    if (Voltage < VLimit) {
        pps.setOutputVoltage(Voltage);
        return true;
    }
    else {return false;}
}

bool PPS::SetEnable(float Enable) {
    if (Enable == 1.0) {pps.setPowerEnable(true);}
    else if (Enable == 0.0) {pps.setPowerEnable(false);}
    return true;
}

float PPS::GetEnable() {
    if (pps.getPowerEnable()) {return 1.0;}
    else {return 0.0;}
}

float PPS::GetVoltage() {return pps.getReadbackVoltage();}

float PPS::GetCurrent() {return pps.getReadbackCurrent();}

bool PPS::CommandExec(String Command, float Value) {
    ReplyValue = Value;
    if (Command == "SetV") {
        SetVoltage(Value);
        strcpy(ReplyCommand, "SetV");
    }
    else if (Command == "SetVLim") {
        SetVLimit(Value);
        strcpy(ReplyCommand, "SetVLim");
    }
    else if (Command == "SetCurr") {
        SetCurrent(Value);
        strcpy(ReplyCommand, "SetCurr");
    }
    else if (Command == "SetCurrLim") {
        SetCurrLimit(Value);
        strcpy(ReplyCommand, "SetCurrLim");
    }
    else if (Command == "SetEn") {
        SetEnable(Value);
        strcpy(ReplyCommand, "SetEn");
    }
    else if (Command == "GetV") {
        ReplyValue = GetVoltage();
        strcpy(ReplyCommand, "GetV");
    }
    else if (Command == "GetCurr") {
        ReplyValue = GetCurrent();
        strcpy(ReplyCommand, "GetCurr");
    }
    else {return false;}

    return true;
}