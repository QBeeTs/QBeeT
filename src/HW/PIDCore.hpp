#ifndef __PIDCore_H
#define __PIDCore_H

#include "Arduino.h"
#include <M5unified.h>
#include "Device.hpp"
#include "VoltMeter.hpp"
#include "DAC2.hpp"

class PIDCore: public Device {
    public:

      VoltMeter *Voltmeter; // Pointer to a VMeter object
      M5DAC2 *VoltControl;  // Pointer to a DAC2 object

      float P = 0.0;  // Value of the P part of the PID feedback loop
      float I = 0.0;  // Value of the I part of the PID feedback loop
      float D = 0.0;  // Value of the D part of the PID feedback loop

      float Offset = 0.0;   // Value of the Offset part of the PID feedback loop
      float Setpoint = 0.0; // Value of the setpoint of the PID feedback loop

      float Error = 0.0; // Value of the error of the PID feedback loop calculated as Error = Measured voltage - Setpoint
      float Integral = 0.0; // Variable to cumulate the integral part of the PID loop
      float Feedback = 0.0; // Value of the feedback voltage to apply in the PID loop

      float HighLimit = 5000; // Maximum safety voltage value to apply with DAC2 after which the PID loop fall out of lock
      float LowLimit = 0.0; // Minimum safety voltage value to apply with DAC2 after which the PID loop fall out of lock

      int TouchCount = 0;
      TaskHandle_t PIDHandler = NULL;

      /**
       * @brief Initializes the PID controller by allocating pointers to the DAC2 and VMeter units
       * 
       * This function allocates two pointers to the DAC2 and VMeter unit.
       * 
       * @param Dac2 Pointer to a Dac2 object used in the PID controller.
       * 
       * @param VMeter Pointer to a VMeter object used in the PID controller.
       * 
       * @return No return
       */
      void Begin(M5DAC2 *Dac2, VoltMeter *VMeter);

      /**
       * @brief Set the upper limit for the feedback voltage
       *
       * This function sets the upper limit for the feedback voltage in mV. This is set by default to 5 V. If the feedback voltage goes
       * beyond this limit the PID controller falls out of lock. 
       * 
       * @param Value Float value of the the upper limit in mV
       *  
       * @return No return
       */ 
      void SetHighLimit(float Value);
      
      /**
       * @brief Set the lower limit for the feedback voltage
       *
       * This function sets the lower limit for the feedback voltage in mV. This is set by default to 0 V. If the feedback voltage goes
       * below this limit the PID controller falls out of lock. 
       * 
       * @param Value Float value of the the lower limit in mV
       *  
       * @return No return
       */ 
      void SetLowLimit(float Value);

      /**
       * @brief Set the sampling rate of the VMeter.
       *
       * This function sets the sampling rate of the device. The allowed values are 8, 16, 32, 64, 128, 250, 475, 860 Hz.
       * 
       * @param Sampling Float value of the sampling rate
       * 
       * @return True if it is set to an appropriate sample rate, otherwise false
       */      
      void SetRate(float Sampling);

      /**
       * @brief Sets the output voltage range of the DAC2 unit.
       *
       * This function sets the output voltage range of the DAC2 unit. Only two options are available (5V or 10V).
       *
       * @param Range Unsigned integer indicating the range of the device (still not fully clear how it works ??).
       * 
       * @return No return
       *
       * @note For the moment this function needs further investigations and it seems to work only in the 5V mode.
       */    
      void SetRange(float Range);
      
      /**
       * @brief Set P Value.
       *
       * This function set the P value of the PID controller. Default value if not set is 0
       * 
       * @param Value The float value associated to the P part of the PID.
       * 
       * @return No return
       */ 
      void SetP(float Value);

      /**
       * @brief Set I Value.
       *
       * This function set the I value of the PID controller. Default value if not set is 0
       * 
       * @param Value The float value associated to the I part of the PID.
       * 
       * @return No return
       */ 
      void SetI(float Value);
      
      /**
       * @brief Set D Value.
       *
       * This function set the D value of the PID controller. Default value if not set is 0
       * 
       * @param Value The float value associated to the D part of the PID.
       * 
       * @return No return
       *
       * @note For the moment the D part is not implemented because in most cases unnecessary. Left for future development.
       */ 
      void SetD(float Value);
      
      /**
       * @brief Set Offset Value.
       *
       * This function set the Offset value of the PID controller. Default value if not set is 0
       * 
       * @param Value The float value associated to the Offset part of the PID.
       * 
       * @return No return
       */ 
      void SetOffset(float Value);
      
      /**
       * @brief Set Setpoint Value.
       *
       * This function set the SetPoint value of the PID controller. Default value if not set is 0
       * 
       * @param Value The float value associated to the SetPoint part of the PID.
       * 
       * @return No return
       */ 
      void SetSetpoint(float value);

      /**
       * @brief Calculate the feedback function.
       *
       * This function calculate the feedback voltage to apply in the PID loop. The formula used in this implementation is the following:
       * Feedback = P*(Error + I*Integral) + Offset
       * 
       * where:
       * 
       * Error = (Voltage - SetPoint) and Integral is the iterative sums of the errors.
       * 
       * @param Voltage The float value associated to the voltage acquired in the PID loop.
       * 
       * @return No return
       */ 
      void CalculateFeedback(float Voltage);

      /**
       * @brief Reads the voltage from the VMeter.
       *
       * This function reads the voltage from the VMeter.
       * 
       * @return the float value of the voltage.
       */    
      float ReadVoltage();

      /**
       * @brief Sets the output voltage of the unit.
       *
       * This function Sets the output voltage of the units. This voltage is limited by the output voltage range. In 
       * this function the voltage value is calculated from the DAC value is set.
       *
       * @param millivolts The voltage in millivolts that you want to set on the unit.
       * 
       * @return True if the initialization was successful and the device is responsive,
       *         false otherwise.
       * 
       * @note For the moment the default channel used in the PID module is the channel 0 of the DAC2. 
       * In future developments both channels will be supported.
       */  
      void SetVoltage(float Value);

      /**
       * @brief Command executing routine.
       *
       * This function roll through the available commands and execute the desired one.
       *
       * @param Command The command that needs to be executed.
       * 
       * @param Value The float value associated to the command.
       * 
       * @return True if the command was successfully executed, false otherwise.
       *
       */ 
      bool CommandExec(String Command, float Value) override;
    
      /**
       * @brief Starts the PID loop.
       *
       * This function starts the PID loop. This will continue until the microcontroller is reset or the
       * PID falls out of lock
       *
       * @return No returns
       */ 
      void StartPID();


};

#endif
