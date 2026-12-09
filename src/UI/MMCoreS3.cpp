#include "MMCoreS3.hpp"

bool MMCoreS3::WaitForTouch() {
    while(true) {
        M5.update();
        TouchCount = M5.Touch.getCount();
        if (TouchCount){break;}
        MenuIndex = 0;
        }
    return true;
}

void MMCoreS3::StartMenu(int DeviceType, bool Mute) {
    M5.Speaker.tone(10000, 10);
    M5.Lcd.setTextSize(2);  // Set the text size to 2.
    M5.Lcd.setFont(&fonts::FreeMonoBold9pt7b);
    M5.Lcd.fillRoundRect(0,35,320,55,8,ORANGE);
    M5.Lcd.setCursor(15, 45);
    M5.Lcd.setTextColor(BLACK);
    M5.Lcd.println("-   QBeeT   -\n");

    M5.Lcd.setFont(&fonts::FreeMonoBold12pt7b);
    M5.Lcd.setTextColor(ORANGE);
    M5.Lcd.setTextSize(1);  // Set the text size to 1
    if (DeviceType == 1) {M5.Lcd.println(" Voltage Control Mode\n");}
    else if (DeviceType == 2) {M5.Lcd.println(" Voltage Reader Mode\n");}
    else if (DeviceType == 3) {M5.Lcd.println(" PID Controller Mode\n");}
    else if (DeviceType == 4) {M5.Lcd.println("   Elliptec Bus Mode\n");}
    else if (DeviceType == 5) {M5.Lcd.println("   Power Supply Mode\n");}
    else if (DeviceType == 7) {M5.Lcd.println("  Motor Control Mode\n");}
    else if (DeviceType == 8) {M5.Lcd.println("    ENV Sensor Mode\n");}
    else if (DeviceType == 9) {M5.Lcd.println("    Water Unit Mode\n");}
    else {M5.Lcd.println("         Ver. 0.1\n\n");}

    M5.Lcd.println("Created By D. Fioretto\n");
    M5.Lcd.println("    Click to start!");
    WaitForTouch();    
    M5.Lcd.clear();
}

void MMCoreS3::SetMenuTitle(String Title) {
    M5.Lcd.setTextColor(BLACK);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(20, 10);
    M5.Lcd.fillRoundRect(0,0,320,40,8,ORANGE);
    M5.Lcd.println(Title);
    M5.Lcd.setTextColor(ORANGE);
}

void MMCoreS3::CommMenu() {
    SetMenuTitle("  Select interface");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 60);
    M5.Lcd.println("   QHive");
    M5.Lcd.setCursor(0, 100);
    M5.Lcd.println("   Serial USB\n\n");
    M5.Lcd.setCursor(0, 140);
    M5.Lcd.println("   Direct Control");
    M5.Lcd.setCursor(0, 200);
    M5.Lcd.println("          OK");                            
    while(true) {
        M5.update();
        TouchCount = M5.Touch.getCount();
        if (TouchCount){
            TouchPoint = M5.Touch.getTouchPointRaw();
            if (TouchPoint.y > 60 and TouchPoint.y < 100 and not(CommIndex==1)) {
                M5.Lcd.fillRect(0, 60, 30, 180, BLACK);
                M5.Lcd.setCursor(0, 60);
                M5.Lcd.print("->");                                                             
                CommIndex = 1;
            }
            else if (TouchPoint.y > 100 and TouchPoint.y < 140 and not(CommIndex==2)) {
                M5.Lcd.fillRect(0, 60, 30, 180, BLACK);
                M5.Lcd.setCursor(0, 100);
                M5.Lcd.print("->");                                
                CommIndex = 2;
            }
            else if (TouchPoint.y > 140 and TouchPoint.y < 180 and not(CommIndex==3)) {
                M5.Lcd.fillRect(0, 60, 30, 180, BLACK);
                M5.Lcd.setCursor(0, 140);
                M5.Lcd.print("->");                     
                CommIndex = 3;
            }
            else if (TouchPoint.y > 180 and TouchPoint.y < 240) {
                M5.Lcd.setCursor(0, 200);
                M5.Lcd.println("       -> OK");
                if (CommIndex == 1 or CommIndex == 2 or CommIndex == 3) {
                    M5.Lcd.clear();
                    break;
                }                             
            }
        }
    }
    M5.delay(1);
}

void MMCoreS3::DisplayParameters(String Device, String Comm, String Val) {
    M5.Lcd.setTextSize(1);
    M5.Lcd.fillRect(0, 100, 240, 320, BLACK);
    M5.Lcd.setCursor(0, 100);
    M5.Lcd.print("Dev: ");
    M5.Lcd.println(Device);
    M5.Lcd.setCursor(0, 130);
    M5.Lcd.print("Com: ");
    M5.Lcd.println(Comm);
    M5.Lcd.setCursor(0, 160);
    M5.Lcd.print("Val: ");
    M5.Lcd.println(Val);
}

void MMCoreS3::SerialMenu(String Device = "None", String Comm = "None", String Val = "None") {
    M5.Lcd.clear();
    SetMenuTitle("   Serial Command");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 60);
    M5.Lcd.println("   Connected via USB");
    DisplayParameters(Device, Comm, Val);
}

void MMCoreS3::QHiveMenu(String Device = "None", String Comm = "None", String Val = "None") {
    M5.Lcd.clear();
    SetMenuTitle("   QHive Command");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 60);
    M5.Lcd.println("MAC: " + MACAddress);
    DisplayParameters(Device, Comm, Val);
}

void MMCoreS3::StartInterface(int DeviceType, bool Mute) {
    StartMenu(DeviceType, Mute);
    CommMenu();
}
