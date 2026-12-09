#ifndef __MMCoreS3_H
#define __MMCoreS3_H

#include <M5unified.h>
#include <Arduino.h>
#include "UI.hpp"

class MMCoreS3: public UI{
    public:
        /* Menu Parameters */
        int TouchCount;
        m5gfx::touch_point_t TouchPoint;
        
        /* General Menu methods */
        bool WaitForTouch(); 
        void SetMenuTitle(String Title) override;
        void DisplayParameters(String Device, String Comm, String Val) override;
        
        /* Single Menu methods */
        void StartMenu(int DeviceType, bool Mute) override;
        void CommMenu() override;
        void SerialMenu(String Device, String Comm, String Val) override;
        void QHiveMenu(String Device, String Comm, String Val) override;
        //void DebugInterface(String DebugText);

        void StartInterface(int DeviceType, bool Mute) override;

};

#endif