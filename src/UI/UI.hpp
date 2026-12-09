#ifndef __UI_H
#define __UI_H

#include <M5unified.h>
#include <Arduino.h>

class UI {
    public:
        /* Menu Parameters */
        int MenuIndex = 0;
        int CommIndex = 0;
        bool ParingStatus = false;
        
        String MACAddress;

        String Command;
        String Value_Command;

        /* General Menu methods */
        virtual void SetMenuTitle(String Title) {return;};
        virtual void DisplayParameters(String Device, String Comm, String Val){return;};
        
        /* Single Menu methods */
        virtual void StartMenu(int DeviceType, bool Mute){return;};
        virtual void CommMenu(){return;};
        virtual void SerialMenu(String Device, String Comm, String Val){return;};
        virtual void QHiveMenu(String Device, String Comm, String Val){return;};

        virtual void StartInterface(int DeviceType, bool Mute){return;};

};

#endif