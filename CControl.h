#pragma once

#include <string>
#include "Serial.h"

enum CommandType { DIGITAL =  0, ANALOG, SERVO };

/// @brief Control class for ELEX4618 embedded system communication
class CControl {
private:
   //
   // COMMENT VARIABLES
   //
   Serial _com;

public:
   /// @brief Constructor
   CControl();

   /// @brief Destructor
   ~CControl();

   /// @brief Initializes serial port connection
   /// @param comport COM port number (e.g., 3 for COM3)
   void init_com(int comport);

   /// @brief Gets data from embedded system
   /// @param type DIGITAL, ANALOG, or SERVO
   /// @param channel Channel number to read
   /// @param result Reference to store result
   /// @return true if successful, false if timeout
   bool get_data(int type, int channel, int& result);

   /// @brief Sets data on embedded system
   /// @param type DIGITAL, ANALOG, or SERVO
   /// @param channel Channel number to write
   /// @param val Value to write
   /// @return true if successful, false if timeout
   bool set_data(int type, int channel, int val);

   /// @brief Gets analog input as percentage
   /// @param channel Analog channel to read
   /// @return Value as percentage (0.0 to 1.0), -1.0 on error
   float get_analog(int channel);

   /// @brief Reads and debounces a digital input
   /// @param channel Digital channel to read
   /// @return true if button pressed, false otherwise
   bool get_button(int channel);
   };