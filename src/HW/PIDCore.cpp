#include "PIDCore.hpp"

void PIDCore::Begin(M5DAC2 *Dac2, VoltMeter *VMeter) {
  VoltControl = Dac2;
  Voltmeter = VMeter;
}

void PIDCore::SetHighLimit(float Value) {HighLimit = Value;}

void PIDCore::SetLowLimit(float Value) {LowLimit = Value;}

void PIDCore::SetP(float Value) {P = Value;}

void PIDCore::SetI(float Value) {I = Value;}

void PIDCore::SetD(float Value) {D = Value;}

void PIDCore::SetOffset(float Value) {Offset = Value;}

void PIDCore::SetSetpoint(float Value) {Setpoint = Value;}

void PIDCore::CalculateFeedback(float Voltage) {
  Error = Voltage-Setpoint;
  Integral = Integral + Error;
  Feedback = P*(Error+I*Integral)+Offset;
}

void PIDCore::StartPID() {
  Integral = 0.0;
  while(true) {
    CalculateFeedback(Voltmeter->ReadVoltage());
    //TouchCount = M5.Touch.getCount();
    if (Feedback > HighLimit || Feedback < LowLimit) {
      break;
    }
    VoltControl->SetVoltage(uint16_t(Feedback), 0);
  }
}

float PIDCore::ReadVoltage() {
    return Voltmeter->ReadVoltage();
}

void PIDCore::SetRate(float Sampling) {
    Voltmeter->SetRate(Sampling);
}

void PIDCore::SetRange(float Range) {
    VoltControl->CommandExec("SetRange", Range);
}

void PIDCore::SetVoltage(float Value) {
    VoltControl->SetVoltage(uint16_t(Value), 0);
}

bool PIDCore::CommandExec(String Command, float Value) {
    ReplyValue = Value;
    if (Command == "SetP") {
        SetP(Value);
        strcpy(ReplyCommand, "SetP");
    }
    else if (Command == "SetI") {
        SetI(Value);
        strcpy(ReplyCommand, "SetI");
    }
    else if (Command == "SetD") {
        SetI(Value);
        strcpy(ReplyCommand, "SetD");
    }
    else if (Command == "SetOS") {
        SetOffset(Value);
        strcpy(ReplyCommand, "SetOS");
    }
    else if (Command == "SetSP") {
        SetSetpoint(Value);
        strcpy(ReplyCommand, "SetSP");
    }
    else if (Command == "ReadVolt") {
        ReplyValue = ReadVoltage();
        strcpy(ReplyCommand, "ReadVolt");
    }
    else if (Command == "SetVolt") {
        SetVoltage(Value);
        strcpy(ReplyCommand, "SetVolt");
    }
    else if (Command == "SetRate") {
        SetRate(Value);
        strcpy(ReplyCommand, "SetRate");
    }
    else if (Command == "SetRange") {
        SetRange(Value);
        strcpy(ReplyCommand, "SetRange");
    }
    else if (Command == "SetHL") {
        SetHighLimit(Value);
        strcpy(ReplyCommand, "SetHL");
    }
    else if (Command == "SetLL") {
        SetLowLimit(Value);
        strcpy(ReplyCommand, "SetLL");
    }
    else if (Command == "StartPID") {
        strcpy(ReplyCommand, "StartPID");
        //PIDHandler = true;
        StartPID();
        //xTaskCreatePinnedToCore(this -> StartPID, "PID Stabilization", 4096, NULL, 1, NULL, 0);
        // Create Task 2: Run on Core 1, stack size 4096 bytes, priority 1
        //xTaskCreatePinnedToCore(
        //task2,          // Function to run
        //"Task 2",       // Task name
        //4096,           // Stack size
        //NULL,           // Parameters
        //1,              // Priority (same as Task 1)
        //NULL,           // Task handle
        //1               // Core ID);
    }
    else {return false;}

    return true;    
}