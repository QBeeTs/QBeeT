#include "VoltMeter.hpp"

bool VoltMeter::Begin(int SDA, int SCL) {
    while (!Vmeter.begin(&Wire, M5_UNIT_VMETER_I2C_ADDR, SDA, SCL, 400000U)) {
        Serial.println("Unit Vmeter Init Fail");
        delay(1000);
    }
    Vmeter.setEEPROMAddr(M5_UNIT_VMETER_EEPROM_I2C_ADDR);
    Vmeter.setMode(ADS1115_MODE_SINGLESHOT);
    Vmeter.setRate(ADS1115_RATE_8);
    Vmeter.setGain(ADS1115_PGA_512);
    // | PGA      | Max Input Voltage(V) |
    // | PGA_6144 |        128           |
    // | PGA_4096 |        64            |
    // | PGA_2048 |        32            |
    // | PGA_512  |        16            |
    // | PGA_256  |        8             |

    resolution = Vmeter.getCoefficient() / M5_UNIT_VMETER_PRESSURE_COEFFICIENT;
    calibration_factor = Vmeter.getFactoryCalibration();
    return true;
}

float VoltMeter::ReadVoltage() {
    int16_t adc_raw = Vmeter.getSingleConversion();
    float voltage   = adc_raw * resolution * calibration_factor;
    return voltage;
}

bool VoltMeter::SetRate(float Sampling) {
    if (Sampling == 8.0) {Vmeter.setRate(ADS1115_RATE_8);}
    else if (Sampling == 16.0) {Vmeter.setRate(ADS1115_RATE_16);}
    else if (Sampling == 32.0) {Vmeter.setRate(ADS1115_RATE_32);}
    else if (Sampling == 64.0) {Vmeter.setRate(ADS1115_RATE_64);}
    else if (Sampling == 128.0) {Vmeter.setRate(ADS1115_RATE_128);}
    else if (Sampling == 250.0) {Vmeter.setRate(ADS1115_RATE_250);}
    else if (Sampling == 475.0) {Vmeter.setRate(ADS1115_RATE_475);}
    else if (Sampling == 860) {Vmeter.setRate(ADS1115_RATE_860);}
    else {return false;}
    return true;
}

bool VoltMeter::CommandExec(String Command, float Value) {
    if (Command == "ReadVolt") {
        ReplyValue = ReadVoltage();
        strcpy(ReplyCommand, "ReadVolt");
    }
    else if (Command == "SetRate") {
        ReplyValue = 1.0;
        SetRate(Value);
        strcpy(ReplyCommand, "SetRate");
    }
    else {return false;}

    return true;
}