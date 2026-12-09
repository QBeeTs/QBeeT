#include "MMSC2Plus.hpp"

// Screen size is 135*240

void MMSC2Plus::Begin(TwoWire* Wire) {
    I2CWire = Wire;
    EncoderC.begin(I2CWire, MINIENCODERC_ADDR, 0, 26, 100000UL);
    EncoderC.I2C_Address = EncoderC.getI2CAddress(); 
}

void MMSC2Plus::StartMenu(int DeviceType, bool Mute) {
    M5.Lcd.setRotation(1);
    M5.Lcd.setTextSize(1);  // Set the text size to 2.
    M5.Lcd.setFont(&fonts::FreeMonoBold12pt7b);
    M5.Lcd.fillRoundRect(0,5,240,30,8,ORANGE);
    M5.Lcd.setCursor(10, 10);
    M5.Lcd.setTextColor(BLACK);
    M5.Lcd.println("-    QBeeT    -\n");

    M5.Lcd.setCursor(0, 45);
    M5.Lcd.setFont(&fonts::FreeMonoBold9pt7b);
    M5.Lcd.setTextColor(ORANGE);
    M5.Lcd.setTextSize(1);  // Set the text size to 1
    if (DeviceType == 0) {M5.Lcd.println(" Internal Sensor Mode\n");}
    else if (DeviceType == 1) {M5.Lcd.println(" Voltage Control Mode\n");}
    else if (DeviceType == 2) {M5.Lcd.println(" Voltage Reader Mode\n");}
    else if (DeviceType == 3) {M5.Lcd.println(" PID Controller Mode\n");}
    else if (DeviceType == 4) {M5.Lcd.println("   Elliptec Bus Mode\n");}
    else if (DeviceType == 5) {M5.Lcd.println("   Power Supply Mode\n");}
    else if (DeviceType == 7) {M5.Lcd.println("  Motor Control Mode\n");}
    else if (DeviceType == 8) {M5.Lcd.println("    ENV Sensor Mode\n");}
    else if (DeviceType == 9) {M5.Lcd.println("    Water Unit Mode\n");}
    else {M5.Lcd.println("         Ver. 0.1\n\n");}

    M5.Lcd.println("Creator: DA Fioretto\n");
    M5.Lcd.println("   Click to start!");
    while (EncoderC.getButtonStatus()) {
        M5.update();
        if(M5.BtnA.wasReleasedAfterHold()) {break;}
        delay(100);
    }
    M5.Lcd.clear();
}

void MMSC2Plus::SetMenuTitle(String Title) {
    M5.Lcd.setTextColor(BLACK);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setFont(&fonts::FreeMonoBold12pt7b);
    M5.Lcd.setCursor(10, 10);
    M5.Lcd.fillRoundRect(0,5,240,30,8,ORANGE);
    M5.Lcd.println(Title);
    M5.Lcd.setTextColor(ORANGE);
    M5.Lcd.setFont(&fonts::FreeMonoBold9pt7b);

}

void MMSC2Plus::StartInterface(int DeviceType, bool Mute) {
    StartMenu(DeviceType, Mute);
    CommMenu();
}

void MMSC2Plus::CommMenu() {
    SetMenuTitle("Select interface");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 45);
    M5.Lcd.println("   QHive");
    M5.Lcd.setCursor(0, 75);
    M5.Lcd.println("   Serial USB\n\n");
    M5.Lcd.setCursor(0, 105);
    M5.Lcd.println("   Direct Control");
    delay(1000);
    while ((EncoderC.getButtonStatus())) {
        M5.update();
        if (M5.BtnA.wasClicked()) {ClickCount = ((ClickCount + 1) % 3);}
        EncCount = ((EncoderC.getEncoderValue() + ClickCount) % 3);

        if (EncCount == 0){
            M5.Lcd.fillRect(0, 40, 30, 135, BLACK);
            M5.Lcd.setCursor(0, 45);
                M5.Lcd.print("->");                                                             
                CommIndex = 1;
        } 
        else if (EncCount == 1){
            M5.Lcd.fillRect(0, 40, 30, 135, BLACK);
            M5.Lcd.setCursor(0, 75);
                M5.Lcd.print("->");                                                             
                CommIndex = 2;
        }
        else if (EncCount == 2){
            M5.Lcd.fillRect(0, 40, 30, 135, BLACK);
            M5.Lcd.setCursor(0, 105);
                M5.Lcd.print("->");                                                             
                CommIndex = 3;
        }
        if(M5.BtnA.wasReleasedAfterHold()) {break;}                          
    }
    M5.Lcd.clear();
}

void MMSC2Plus::DisplayParameters(String Device, String Comm, String Val) {
    M5.Lcd.setTextSize(1);
    M5.Lcd.fillRect(0, 70, 240, 135, BLACK);
    M5.Lcd.setCursor(0, 70);
    M5.Lcd.print("Dev:");
    M5.Lcd.println(Device);
    M5.Lcd.setCursor(0, 90);
    M5.Lcd.print("Com:");
    M5.Lcd.println(Comm);
    M5.Lcd.setCursor(0, 110);
    M5.Lcd.print("Val:");
    M5.Lcd.println(Val);
}

void MMSC2Plus::SerialMenu(String Device = "None", String Comm = "None", String Val = "None") {
    M5.Lcd.clear();
    SetMenuTitle("Serial Command");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 45);
    M5.Lcd.println("Connected via USB");
    DisplayParameters(Device, Comm, Val);
}

void MMSC2Plus::QHiveMenu(String Device = "None", String Comm = "None", String Val = "None") {
    M5.Lcd.clear();
    SetMenuTitle(" QHive Command");
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(0, 45);
    M5.Lcd.println("MAC:" + MACAddress);
    DisplayParameters(Device, Comm, Val);
}
