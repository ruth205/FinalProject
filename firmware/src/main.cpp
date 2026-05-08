#include "../include/config.h"
#include <stdio.h>

#ifndef NATIVE_BUILD
#include <Arduino.h>
#include "../include/emg.h"
#include "../include/imu.h"
#include "../include/power_monitor.h"
#include "../include/fsr.h"
#include "../include/servo_control.h"
#include "../include/classifier.h"
#include "../include/logger.h"

void setup() {
  Serial.begin(SERIAL_BAUD);
  firmware::logger::init();
  firmware::emg::init();
  firmware::imu::init();
  firmware::power::init();
  firmware::fsr::init();
  firmware::servo::init();
  firmware::classifier::init();
  Serial.println("Prosthetic firmware starting...");
}

void loop() {
  delay(1000);
}

#else
#include <iostream>
int main() {
  std::cout << "Native build: firmware main stub running." << std::endl;
  // Basic self-test of interfaces
  return 0;
}
#endif
