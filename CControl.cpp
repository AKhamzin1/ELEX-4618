#include "stdafx.h"
#include "CControl.h"
#include "Serial.h"
#include <string>
#include <sstream>
#include <chrono>
#include <thread>
#include <iostream>


CControl::CControl() {};

CControl::~CControl() {};

void CControl::init_com(int comport) {
   std::string port = "COM" + std::to_string(comport);
   _com.open(port, 115200);
   _com.flush();
   if (_com.is_open()) {
      std::cout << std::endl << "Connected fr";
      }
   }

bool CControl::get_data(int type, int channel, int& result) {
   _com.flush();
   std::string cmd = "G " + std::to_string(type) + " " + std::to_string(channel) + "\n";
   _com.write(cmd.c_str(), cmd.length());
   std::this_thread::sleep_for(std::chrono::milliseconds(10));

   char rx[32];
   int bytes = _com.read(rx, sizeof(rx) - 1);

   if (bytes > 0) {
      rx[bytes] = '\0';

      char ack;
      int rx_type, rx_channel, rx_value;

      if (sscanf(rx, "%c %d %d %d", &ack, &rx_type, &rx_channel, &rx_value) == 4) {
         if (ack == 'A' && rx_type == type && rx_channel == channel) {
            result = rx_value;
            return true;
            }
         }
      }
   else {
      return false;
      }
   }

bool CControl::set_data(int type, int channel, int val) {
   std::string cmd = "S " + std::to_string(type) + " " + std::to_string(channel) + " " + std::to_string(val) + "\n";
   _com.write(cmd.c_str(), cmd.length());

   char rx[32];
   int bytes = _com.read(rx, sizeof(rx) - 1);

   if (bytes > 0) {
      rx[bytes] = '\0';

      char ack;
      int rx_type, rx_channel, rx_value;

      if (sscanf(rx, "%c %d %d %d", &ack, &rx_type, &rx_channel, &rx_value) == 4) {
         if (ack == 'A' && rx_type == type && rx_channel == channel && rx_value == val) {
            return true;
            }
         else {
            return false;
            }
         }
      else {
         return false;
         }
      }
   }

float CControl::get_analog(int channel) {
   int result;
   if (get_data(ANALOG, channel, result)) {
      return result / 4096.0f;
      }
   return -1.0f;
   }

bool CControl::get_button(int channel) {
   int result;
   int previous_level;
   get_data(DIGITAL, channel, previous_level);
   auto start_time = std::chrono::steady_clock::now();

   while (std::chrono::steady_clock::now() - start_time < std::chrono::milliseconds(500)) {
      if (get_data(DIGITAL, channel, result)) {
         if (previous_level && !result) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            get_data(DIGITAL, channel, result);
            if (!result) {
               return true;
               }
            }
         previous_level = result;
         }
      }
   return false;
   }


