#include "DAC2.hpp"
#include <Arduino.h>

bool M5DAC2::Begin(TwoWire* Wire) {
    I2CWire = Wire;

    if (!IsConnected()) {return false;}
    return SetOutputRange(OUTPUT_RANGE_10V);

}

bool M5DAC2::IsConnected() {
    I2CWire->beginTransmission(GP8413_ADDRESS);
    return (I2CWire->endTransmission() == 0);
}

bool M5DAC2::SetOutputRange(uint8_t range) {
    if (range > OUTPUT_RANGE_10V) {return false;}
    I2CWire->beginTransmission(GP8413_ADDRESS);
    I2CWire->write(GP8413_REG_CONFIG);
    I2CWire->write(range);

    return (I2CWire->endTransmission() == 0);
}

bool M5DAC2::SetDACValue(uint16_t value, uint8_t channel) {
    if (channel > 1) {return false;}
    uint16_t valueDAC = constrain(value, 0, 32767);

    uint8_t reg = (channel == 0) ? GP8413_REG_CH0 : GP8413_REG_CH1;
    uint8_t lsb = valueDAC & 0xFF;
    uint8_t msb = (valueDAC >> 8) & 0xFF;

    I2CWire->beginTransmission(GP8413_ADDRESS);
    I2CWire->write(reg);
    I2CWire->write(lsb);
    I2CWire->write(msb);

    return (I2CWire->endTransmission() == 0);
}

bool M5DAC2::SetVoltage(uint16_t millivolts, uint8_t channel) {
    if (channel > 1) {return false;}
    uint16_t dacValue = map(millivolts, 0, 5000, 0, 32767);
    return SetDACValue(dacValue, channel);
}

bool M5DAC2::CommandExec(String Command, float Value) {
    ReplyValue = Value;
    if (Command == "SetVolt0") {
        SetVoltage(uint16_t(Value), 0);
        strcpy(ReplyCommand, "SetVolt0");
    }
    else if (Command == "SetVolt1") {
        SetVoltage(uint16_t(Value), 1);
        strcpy(ReplyCommand, "SetVolt1");
    }
    else if (Command == "SetRange") {
        strcpy(ReplyCommand, "SetRange");
        if(Value == 5.0) {SetOutputRange(OUTPUT_RANGE_5V);}
        else if(Value == 10.0) {SetOutputRange(OUTPUT_RANGE_10V);}
        else {return false;}
    }
    else {return false;}

    return true;
}
