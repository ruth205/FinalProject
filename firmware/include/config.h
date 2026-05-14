// Project-wide pin and constant definitions
#pragma once

#ifndef CONFIG_H
#define CONFIG_H

// Build guard: define NATIVE_BUILD for host builds (PlatformIO `native` env)
#if defined(NATIVE_BUILD)
#define HARDWARE_PRESENT 0
#else
#define HARDWARE_PRESENT 1
#endif

// Pins (ESP32 GPIO numbers)
#define PIN_EMG_A0 34
#define PIN_EMG_A1 35
#define PIN_EMG_A2 32
#define PIN_EMG_A3 33

#define PIN_FSR_0 36
#define PIN_FSR_1 39
#define PIN_FSR_2 37
#define PIN_FSR_3 38

#define I2C_SDA 21
#define I2C_SCL 22

// INA219 addresses
#define INA219_ADDR_LOGIC 0x40
#define INA219_ADDR_SERVOS 0x41

// Sampling
#define SAMPLE_RATE_HZ 1000
#define WINDOW_MS 200

#endif // CONFIG_H
#pragma once
 
// =============================================================================
//  config.h — Central hardware configuration
//  Neuromorphic Prosthetic Control System
//
//  ALL hardware-specific constants live here. Change values in this file only.
//  Never hard-code pin numbers or magic numbers in .cpp files.
//
//  ESP32-WROOM-32 pinout reference:
//    ADC1 pins (safe to use with WiFi): 32 33 34 35 36 39
//    ADC2 pins (conflict with WiFi):    25 26 27  ← avoid if using WiFi
//    Input-only (no output, no pullup): 34 35 36 39
//    JTAG (avoid in production):        12 13 14 15
//    Strapping pins (boot-sensitive):   0 2 5 12 15
//    I2C default:                       SDA=21 SCL=22
//    UART0 (Serial monitor):            TX=1  RX=3
// =============================================================================
 
 
// ── Compile-time feature flags ────────────────────────────────────────────────
// Set to 1 to enable, 0 to disable. Disabling reduces flash + latency.
 
#define FEATURE_IMU_ENABLED       1   // MPU-6050 orientation data
#define FEATURE_POWER_MON_ENABLED 1   // INA219 power measurement
#define FEATURE_FSR_ENABLED       1   // Fingertip force sensing
#define FEATURE_SERIAL_LOG        1   // CSV logging over UART (disable for eval)
#define FEATURE_WIFI              0   // Not used — keeps ADC2 free
 
 
// ── System ────────────────────────────────────────────────────────────────────
 
#define SERIAL_BAUD          115200
#define LED_PIN              2        // Built-in blue LED (active HIGH)
#define BOOT_DELAY_MS        500      // Settle time after power-on before sampling
 
 
// ── I2C bus ───────────────────────────────────────────────────────────────────
// Shared by INA219 (×2) and MPU-6050. All three are on the same bus.
 
#define I2C_SDA_PIN          21
#define I2C_SCL_PIN          22
#define I2C_FREQ_HZ          400000   // 400 kHz fast-mode — all 3 devices support this
 
 
// ── EMG sensors — MyoWare 2.0 ─────────────────────────────────────────────────
// MyoWare 2.0 output: 0–3.3 V analog envelope. Directly into ESP32 ADC1.
// Use ADC1 only (GPIO 32–39). ADC2 conflicts with WiFi even when WiFi=0
// because the driver still claims the peripheral.
//
// Electrode placement (forearm, pronated):
//   CH0 — Flexor Digitorum Superficialis (palm side, proximal)
//   CH1 — Extensor Digitorum (dorsal side, proximal)
//   CH2 — Flexor Carpi Ulnaris (ulnar/medial)
//   CH3 — Extensor Carpi Radialis (radial/lateral)
 
#define EMG_CH0_PIN          34       // ADC1_CH6 — flexor digitorum
#define EMG_CH1_PIN          35       // ADC1_CH7 — extensor digitorum
#define EMG_CH2_PIN          32       // ADC1_CH4 — flexor carpi ulnaris
#define EMG_CH3_PIN          33       // ADC1_CH5 — extensor carpi radialis
#define EMG_NUM_CHANNELS     4
 
// Sampling — DMA-driven timer ISR at EMG_SAMPLE_RATE_HZ
#define EMG_SAMPLE_RATE_HZ   1000     // 1 kHz — captures up to 500 Hz (Nyquist)
#define EMG_WINDOW_SAMPLES   200      // 200 ms window at 1 kHz
#define EMG_STEP_SAMPLES     100      // 50% overlap → new window every 100 ms
#define EMG_BUFFER_SAMPLES   512      // Circular buffer per channel (power of 2)
 
// ADC resolution and reference
#define EMG_ADC_BITS         12       // 12-bit = 0–4095 counts
#define EMG_ADC_VREF_MV      3300     // ESP32 internal ref ≈ 3300 mV (calibrate)
#define EMG_ADC_ATTEN        ADC_ATTEN_DB_11  // Full 0–3.3V range
 
// Signal conditioning thresholds (ADC counts, tune after calibration)
#define EMG_REST_THRESHOLD   150      // Below this = resting baseline
#define EMG_ACTIVE_THRESHOLD 400      // Above this = clear muscle activation
#define EMG_NOISE_FLOOR      50       // Ignore signals below this
 
// Bandpass filter: 20–500 Hz 4th-order Butterworth (coefficients in emg.cpp)
#define EMG_FILTER_LOW_HZ    20
#define EMG_FILTER_HIGH_HZ   500
 
// Feature vector layout (per channel × 4 channels + IMU):
//   [RMS, MAV, ZCR, WL] × 4 channels = 16 EMG features
//   [roll, pitch, yaw, ax, ay, az, gx, gy] = 8 IMU features (if enabled)
//   Total = 24 features
#define EMG_FEATURES_PER_CH  4        // RMS, MAV, ZCR, WL
#define EMG_FEATURE_VEC_LEN  (EMG_FEATURES_PER_CH * EMG_NUM_CHANNELS)  // 16
#define IMU_FEATURE_LEN      8        // roll pitch yaw ax ay az gx gy
#define TOTAL_FEATURE_LEN    (EMG_FEATURE_VEC_LEN + IMU_FEATURE_LEN)   // 24
 
 
// ── FSR sensors — Interlink FSR 402 ──────────────────────────────────────────
// FSR in voltage divider with 10kΩ pull-down. Output 0–3.3V → ADC1.
// Higher ADC count = more force.
//
//   CH0 — Thumb fingertip
//   CH1 — Index fingertip
//   CH2 — Middle fingertip
//   CH3 — Ring fingertip
 
#define FSR_CH0_PIN          36       // ADC1_CH0 — thumb    (input-only)
#define FSR_CH1_PIN          39       // ADC1_CH3 — index    (input-only)
#define FSR_CH2_PIN          34       // Shared with EMG_CH0 if <4 EMG channels used
                                      // *** RESOLVE before wiring: assign dedicated pin ***
#define FSR_CH3_PIN          35       // *** Same — assign dedicated ADC1 pin ***
#define FSR_NUM_CHANNELS     4
 
// NOTE: ESP32-WROOM-32 has exactly 8 ADC1 channels (GPIO 32–39).
// 4 EMG + 4 FSR = 8 channels — exactly fills ADC1. No conflicts if wired as above.
// Verify with your specific board variant before soldering.
 
#define FSR_SAMPLE_RATE_HZ   100      // Force sampled at 100 Hz (slower than EMG)
#define FSR_OVERLOAD_COUNTS  3000     // ADC counts → triggers safety stop (~0.73 × Vref)
#define FSR_GRIP_TARGET      1500     // Target counts for closed-loop grip force
#define FSR_DEADBAND         100      // PID deadband around grip target
 
 
// ── Servos — 6-DOF arm + adaptive gripper ────────────────────────────────────
// Standard PWM servos: 50 Hz, 500–2500 µs pulse width = 0–180°.
// Uses ESP32Servo library (ledc peripheral, not classic analogWrite).
//
// Joint assignment:
//   BASE     — Rotation about vertical axis
//   SHOULDER — Elevation of upper arm
//   ELBOW    — Forearm angle
//   WRIST_R  — Wrist roll (pronation/supination)
//   WRIST_P  — Wrist pitch (flexion/extension)
//   GRIPPER  — Finger aperture (0° = open, 180° = fully closed)
 
#define SERVO_BASE_PIN       13
#define SERVO_SHOULDER_PIN   12
#define SERVO_ELBOW_PIN      14
#define SERVO_WRIST_R_PIN    27
#define SERVO_WRIST_P_PIN    26
#define SERVO_GRIPPER_PIN    25
#define SERVO_NUM_JOINTS     6
 
#define SERVO_PWM_FREQ_HZ    50
#define SERVO_MIN_US         500      // 0°   — physical end-stop
#define SERVO_MAX_US         2500     // 180° — physical end-stop
 
// Per-joint software angle limits (degrees) — tighter than physical limits.
// Prevents mechanical damage. Tune per your specific arm geometry.
#define SERVO_BASE_MIN       10
#define SERVO_BASE_MAX       170
#define SERVO_BASE_HOME      90
 
#define SERVO_SHOULDER_MIN   20
#define SERVO_SHOULDER_MAX   160
#define SERVO_SHOULDER_HOME  90
 
#define SERVO_ELBOW_MIN      10
#define SERVO_ELBOW_MAX      170
#define SERVO_ELBOW_HOME     90
 
#define SERVO_WRIST_R_MIN    0
#define SERVO_WRIST_R_MAX    180
#define SERVO_WRIST_R_HOME   90
 
#define SERVO_WRIST_P_MIN    30
#define SERVO_WRIST_P_MAX    150
#define SERVO_WRIST_P_HOME   90
 
#define SERVO_GRIPPER_MIN    0        // Fully open
#define SERVO_GRIPPER_MAX    150      // Fully closed (tune — avoid motor stall)
#define SERVO_GRIPPER_HOME   0        // Rest = open
 
// Motion parameters
#define SERVO_INTERP_STEP_MS  20      // Interpolation tick (ms) — smoother = smaller
#define SERVO_MAX_DEG_PER_SEC 120     // Speed limit (degrees/second) per joint
#define SERVO_ESTOP_TIME_MS   50      // Emergency stop: reach safe position within Xms
 
 
// ── INA219 power monitors ─────────────────────────────────────────────────────
// Two INA219 breakout boards on the shared I2C bus.
// Address set by A0/A1 solder jumpers on the breakout board.
//
//   LOGIC rail (0x40): monitors ESP32 + IMU + sensors (A0=GND, A1=GND)
//   SERVO rail (0x41): monitors all 6 servos              (A0=VCC, A1=GND)
 
#define INA219_LOGIC_ADDR    0x40
#define INA219_SERVO_ADDR    0x41
#define INA219_SHUNT_OHMS    0.1f     // 0.1Ω shunt on both boards
#define INA219_MAX_AMPS      2.0f     // Logic rail max (servos need 5A — see note)
#define INA219_SERVO_MAX_A   5.0f     // 6 servos × ~800mA stall each
#define INA219_POLL_MS       100      // Sample power every 100 ms
 
// NOTE: Standard INA219 breakout shunt (0.1Ω, 2W) is undersized for 5A servo load.
// For servo rail: either use a lower shunt (0.01Ω) with adjusted calibration,
// or use an INA260 (integrated shunt, rated to 15A) on the servo rail instead.
// The software calibration is set in power_monitor.cpp — update if you change shunt.
 
 
// ── MPU-6050 IMU ──────────────────────────────────────────────────────────────
// 6-axis IMU (accel + gyro). Mounted on wrist/forearm.
// AD0 pin tied to GND → I2C address 0x68.
// AD0 tied to VCC    → I2C address 0x69 (if adding a second IMU).
 
#define IMU_ADDR             0x68
#define IMU_SAMPLE_RATE_HZ   100      // 100 Hz gyro/accel update
#define IMU_GYRO_RANGE       MPU6050_GYRO_FS_500    // ±500°/s
#define IMU_ACCEL_RANGE      MPU6050_ACCEL_FS_4     // ±4g
#define IMU_DLPF_BW          MPU6050_DLPF_BW_42     // 42 Hz digital low-pass
 
 
// ── Gesture classes ───────────────────────────────────────────────────────────
// Must match the class labels used in the Python ML training pipeline.
// If you add gestures, update: this file, gesture_definitions.md,
// servo_control.cpp (angle arrays), and retrain all models.
 
#define GESTURE_REST          0
#define GESTURE_FIST          1
#define GESTURE_OPEN          2
#define GESTURE_PINCH         3
#define GESTURE_POINT         4
#define GESTURE_WRIST_FLEX    5
#define NUM_GESTURES          6
 
 
// ── FreeRTOS task configuration ───────────────────────────────────────────────
// Stack sizes in bytes (words × 4). Increase if stack overflow occurs.
// Priority: higher number = higher priority. Sensor > Infer > Control > Log.
 
#define TASK_SENSOR_STACK    4096
#define TASK_SENSOR_PRIO     4
#define TASK_SENSOR_CORE     1        // Core 1 — dedicated to timing-critical sampling
 
#define TASK_INFER_STACK     8192     // Larger: holds feature arrays + model buffers
#define TASK_INFER_PRIO      3
#define TASK_INFER_CORE      1        // Core 1 — shares with sensor, lower priority
 
#define TASK_CONTROL_STACK   3072
#define TASK_CONTROL_PRIO    3
#define TASK_CONTROL_CORE    0        // Core 0 — servo PWM generation
 
#define TASK_LOG_STACK       3072
#define TASK_LOG_PRIO        1        // Lowest — logging never blocks higher tasks
#define TASK_LOG_CORE        0
 
 
// ── Derived constants (do not edit) ──────────────────────────────────────────
// Computed from the values above. Changing source values propagates here.
 
#define EMG_SAMPLE_PERIOD_US  (1000000 / EMG_SAMPLE_RATE_HZ)   // 1000 µs
#define EMG_WINDOW_MS         (EMG_WINDOW_SAMPLES * 1000 / EMG_SAMPLE_RATE_HZ) // 200
#define EMG_STEP_MS           (EMG_STEP_SAMPLES   * 1000 / EMG_SAMPLE_RATE_HZ) // 100
#define SERVO_US_RANGE        (SERVO_MAX_US - SERVO_MIN_US)     // 2000 µs
#define SERVO_DEG_TO_US(deg)  (SERVO_MIN_US + ((deg) * SERVO_US_RANGE / 180))
 
 
// ── Static assertions — catch wiring mistakes at compile time ─────────────────
#if EMG_BUFFER_SAMPLES < (EMG_WINDOW_SAMPLES * 2)
  #error "EMG_BUFFER_SAMPLES must be at least 2× EMG_WINDOW_SAMPLES"
#endif
 
#if NUM_GESTURES > 8
  #error "Classifier supports max 8 gesture classes — update model architecture"
#endif
 
#if SERVO_GRIPPER_MAX > 170
  #error "Gripper angle above 170° risks motor stall — check your gripper geometry"
#endif
 
#if (EMG_FEATURE_VEC_LEN + IMU_FEATURE_LEN) != TOTAL_FEATURE_LEN
  #error "TOTAL_FEATURE_LEN mismatch — update derived constant"
#endif