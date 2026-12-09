#include "WaterMeter.hpp"

void WaterMeter::Begin() {
    pinMode(INPUT_PIN, INPUT);
    pinMode(PUMP_PIN, OUTPUT);
    pinMode(25, OUTPUT);
    digitalWrite(25, 0);
}

int WaterMeter::DetectWaterRaw() {
  int rawADC = analogRead(INPUT_PIN);
  return rawADC;
}

void WaterMeter::WaterFlowEnable(bool Status) {
    digitalWrite(PUMP_PIN, Status);
}

float WaterMeter::DetectWater() {
    int WaterRaw = DetectWaterRaw();
    return float(WaterRaw/4096.0);
}

bool WaterMeter::CommandExec(String Command, float Value) {
    ReplyValue = Value;
    if (Command == "DetWat") {
        ReplyValue = DetectWater();
        strcpy(ReplyCommand, "DetWat");
    }

    else if (Command == "FlowEn") {
        if (Value == 1.0) {WaterFlowEnable(true);}
        else {WaterFlowEnable(false);}
        strcpy(ReplyCommand, "FlowEn");
    }
    else {return false;}

    return true;
}