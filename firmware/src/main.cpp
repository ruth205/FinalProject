#include <stdio.h>
#include "config.h"
#include "logger.h"
#include "emg.h"
#include "imu.h"
#include "servo_control.h"
#include "classifier.h"
#ifdef NATIVE_BUILD
#include "native_sim.h"

int main(int argc, char **argv) {
  printf("Native build: starting firmware native simulation\n");
  // Initialise subsystems
  Logger *lg = logger_get();
  if (lg && lg->begin) lg->begin();
  EMGReader *emg = emg_get_reader();
  if (emg && emg->begin) emg->begin();
  IMUReader *imu = imu_get_reader();
  if (imu && imu->begin) imu->begin();
  ServoController *servo = servo_get_controller();
  if (servo && servo->begin) servo->begin();
  Classifier *clf = classifier_get();
  if (clf && clf->begin) clf->begin();

  // Run simulator for a short demo period (seconds)
  native_sim::run_for_seconds(5);

  printf("Native simulation finished. Exiting.\n");
  return 0;
}
#else
// Embedded firmware main would be here (PlatformIO / FreeRTOS setup)
void app_main() {
    // TODO: implement FreeRTOS tasks and ISR-driven sampling
}
#endif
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
