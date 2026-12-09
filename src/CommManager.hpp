#ifndef __CommManager_H
#define __CommManager_H

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <M5unified.h>

#define CHANNEL 1

typedef struct MSGStruct {
    char Command[20];
    float Value;
} MSGStruct;

typedef struct ReplyESPNOW {
    char Command[20];
    bool Err;
    float Value;
} ReplyESPNOW;

typedef struct MsgSerial {
    char CM[32];   // Command
    char DV[32];  // Device
    char VF[32];   // Value Float
    char VS[32];   // Value String  -> It exist to avoid annoying override of types with VF
} MsgSerial;

class CommManager {
    public:
    // KEy variable for estabilishing the CommMode
        bool ESPEnable = false;
        bool SerialEnable = false; 

    // Key variables for stable reception of a message instance
        char startMarker = '<';
        char endMarker = '>';
        char ch;
        int index = 0;
        char receivedChars[32];
        bool RecvOn = false;
        bool NewMsg = false;
        bool CMReceived = false;
    
    // Key variables for composing a command from many messages instances
        MsgSerial RecvReply;
        MsgSerial SentReply;

        bool integrity[4] = {true, true, true, true};

        char MACAddress[32];

        String Reply;

        uint8_t QCBMACAddr[6];
        String Command;
        float Value;

        MSGStruct ESPNOWMsg;
        ReplyESPNOW ESPNOWReply;

    // Full serial communication stack

        void InitParams(); // It initialize the message marsing variables
        bool RecvMsg(); // Receive a message (e.g. a command or a value) and store it into receivedChars array
        bool CheckMsg(char Param[]); // Take a message stored in receivedChars and figure out its integrity
        void ParseMsg(char Param[]); // Take a message stored in receivedChars and figure out its integrity. Then, it extracts its value.
        void ReceiveCommandSerial();
        void SendReply(char * Command, char * ValFl, char * ValStr);


        void IdentifyToHive();
        void ReceiveCommandESPNOW(const uint8_t * MacAddress, const uint8_t *Message, int Size);
        void ReplyBackESPNOW(const uint8_t *MacAddress, ReplyESPNOW Message, int Size);

};

#endif