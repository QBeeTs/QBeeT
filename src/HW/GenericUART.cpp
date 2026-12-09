#include "GenericUART.hpp"
#include <Arduino.h>

bool GenUART::Begin(HardwareSerial *SerialUART) {
    SerialPort = SerialUART;
    //SerialPort->begin(9600, SERIAL_8N1, 18, 17);
    SerialPort->setTimeout(0.1);
    SerialPort->flush();
    return true;
}

bool GenUART::CommandExec(String Command, float Value) {
    ReplyValue = Value;

    SerialPort->print(Command);
    SerialPort->flush();
    while(!Serial.available());
    //char msg [30];
    SerialPort->readBytesUntil('\n', ReplyCommand, sizeof(ReplyCommand) );
    return true;
    //PortC_UART.begin(9600, 8SERIAL_8N1)

}
