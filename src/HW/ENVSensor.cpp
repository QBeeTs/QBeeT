#include "ENVSensor.hpp"

bool ENVSensor::Begin(int SDA, int SCL) {
    if (!sht4.begin(&Wire, SHT40_I2C_ADDR_44, SDA, SCL, 400000U)) {
        delay(500);
    }
    sht4.setPrecision(SHT4X_HIGH_PRECISION);
    sht4.setHeater(SHT4X_NO_HEATER);
    if (!bmp.begin(&Wire, BMP280_I2C_ADDR, SDA, SCL, 400000U)) {
        delay(500);
    }
    /* Default settings from datasheet. */
    bmp.setSampling(BMP280::MODE_NORMAL,     /* Operating Mode. */
                    BMP280::SAMPLING_X2,     /* Temp. oversampling */
                    BMP280::SAMPLING_X16,    /* Pressure oversampling */
                    BMP280::FILTER_X16,      /* Filtering. */
                    BMP280::STANDBY_MS_500); /* Standby time. */
    return true;
}

float ENVSensor::GetTemperature() {
    sht4.update();
    return sht4.cTemp;
}

float ENVSensor::GetTemperatureMean(int Samples) {
    float Temp = 0.0;
    for (int i = 0; i < Samples; i++) {Temp = Temp + GetTemperature()/float(Samples);}
    return Temp;    
}

float ENVSensor::GetHumidity() {
    sht4.update();
    return sht4.humidity;
}

float ENVSensor::GetHumidityMean(int Samples) {
    float Temp = 0.0;
    for (int i = 0; i < Samples; i++) {Temp = Temp + GetHumidity()/float(Samples);}
    return Temp;    
}

float ENVSensor::GetPressure() {
    bmp.update();
    return bmp.pressure;
}

float ENVSensor::GetPressureMean(int Samples) {
    float Temp = 0.0;
    for (int i = 0; i < Samples; i++) {Temp = Temp + GetPressure()/float(Samples);}
    return Temp;    
}

bool ENVSensor::CommandExec(String Command, float Value) {
    if (Command == "GetT") {
        ReplyValue = GetTemperature();
        strcpy(ReplyCommand, "GetT");
    }
    else if (Command == "GetTM") {
        ReplyValue = GetTemperatureMean(int(Value));
        strcpy(ReplyCommand, "GetTM");
    }
    else if (Command == "GetP") {
        ReplyValue = GetPressure();
        strcpy(ReplyCommand, "GetP");
    }
    else if (Command == "GetPM") {
        ReplyValue = GetPressureMean(int(Value));
        strcpy(ReplyCommand, "GetTM");
    }    
    else if (Command == "GetH") {
        ReplyValue = GetHumidity();
        strcpy(ReplyCommand, "GetH");
    }
    else if (Command == "GetHM") {
        ReplyValue = GetHumidityMean(int(Value));
        strcpy(ReplyCommand, "GetTM");
    }
    else {return false;}

    return true;
}
