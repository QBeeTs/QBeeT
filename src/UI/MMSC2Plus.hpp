#ifndef __MMSC2Plus_H
#define __MMSC2Plus_H

#include <M5unified.h>
#include <Arduino.h>
#include "UI.hpp"
#include "UI/Unit_MiniEncoderC.hpp"

class MMSC2Plus: public UI {
    public:
        UNIT_MINIENCODERC EncoderC;
        TwoWire* I2CWire;
        int EncCount = 3;
        int ClickCount = 3;
        
        /* General Menu methods */
        void Begin(TwoWire* Wire);
        void SetMenuTitle(String Title);
        void DisplayParameters(String Device, String Comm, String Val);
        
        /* Single Menu methods */
        void StartMenu(int DeviceType, bool Mute);
        void CommMenu();
        void SerialMenu(String Device, String Comm, String Val);
        void QHiveMenu(String Device, String Comm, String Val);

        void StartInterface(int DeviceType, bool Mute);

};

#endif