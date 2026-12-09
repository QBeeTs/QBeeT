#include "RollerI2CWrapper.hpp"

void RollerI2CWrapper::Begin(UnitRollerI2C *Roller0, UnitRollerI2C *Roller1) {
  Motor0 = Roller0;
  Motor1 = Roller1;

  Motor0->setOutput(0);
  Motor0->setMode(ROLLER_MODE_ENCODER);
  Motor0->setPosMaxCurrent(1000);
  Motor0->setOutput(1);
  delay(100);
  Motor1->setOutput(0);
  Motor1->setMode(ROLLER_MODE_ENCODER);
  Motor1->setPosMaxCurrent(1000);
  Motor1->setOutput(1);
  delay(100);

}

bool RollerI2CWrapper::CommandExec(String Command, float Value) {
    ReplyValue = Value;

    if(Command == "GetPos0") {
        strcpy(ReplyCommand, "GetPos0");
        ReplyValue = Motor0->getPosReadback();
    }
    else if (Command == "GetPos1") {
        strcpy(ReplyCommand, "GetPos1");
        ReplyValue = Motor1->getPosReadback();
    }
    else if(Command == "MoveTo0") {
        strcpy(ReplyCommand, "MoveTo0");
        Motor0->setPos((int32_t)ReplyValue);
    }
    else if(Command == "MoveTo1") {
        strcpy(ReplyCommand, "MoveTo1");
        Motor1->setPos((int32_t)ReplyValue);
    }
    else if(Command == "SetOP0") {
        strcpy(ReplyCommand, "SetOP0");
        Motor0->setOutput((uint8_t)ReplyValue);
    }
    else if(Command == "SetOP1") {
        strcpy(ReplyCommand, "SetOP1");
        Motor1->setOutput((uint8_t)ReplyValue);
    }
    else if(Command == "SetCur0") {
        strcpy(ReplyCommand, "SetCur0");
        Motor0->setCurrent((int32_t)ReplyValue);
    }
    else if(Command == "SetCur1") {
        strcpy(ReplyCommand, "SetCur1");
        Motor1->setCurrent((int32_t)ReplyValue);
    }
    else if(Command == "SetMode0") {
        strcpy(ReplyCommand, "SetMode0");
        switch ((int)ReplyValue) {
            case 1:
                Motor0->setMode(ROLLER_MODE_SPEED);
                break;      
            case 2:
                Motor0->setMode(ROLLER_MODE_POSITION);
                break;      
            case 3:
                Motor0->setMode(ROLLER_MODE_CURRENT);
                break;      
            case 4:
                Motor0->setMode(ROLLER_MODE_ENCODER);
                break;          
            default:
                break;
        }
    }
    else if(Command == "SetMode1") {
        strcpy(ReplyCommand, "SetMode1");
        switch ((int)ReplyValue) {
            case 1:
                Motor1->setMode(ROLLER_MODE_SPEED);
                break;      
            case 2:
                Motor1->setMode(ROLLER_MODE_POSITION);
                break;      
            case 3:
                Motor1->setMode(ROLLER_MODE_CURRENT);
                break;      
            case 4:
                Motor1->setMode(ROLLER_MODE_ENCODER);
                break;          
            default:
                break;
        }
    }
    return true;
}    