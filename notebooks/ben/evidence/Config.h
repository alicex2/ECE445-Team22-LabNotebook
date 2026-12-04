#pragma once
#include <stdint.h>

// EDIT THESE FOR EACH BOARD, then upload the same sketch.
// 0 = LOCAL_TEST (one PCB, no radio, default)
// 1 = CONTROLLER (OLED/buttons and ESP-NOW)
// 2 = TARGET (piezo/LED and ESP-NOW)
#ifndef TT_APP_ROLE
#define TT_APP_ROLE 1
#endif
#ifndef TT_TARGET_ID
#define TT_TARGET_ID 1
#endif

namespace Config {
constexpr uint8_t ROLE = TT_APP_ROLE;
constexpr uint8_t TARGET_ID = TT_TARGET_ID;  // 1, 2 or 3; only for TARGET role
constexpr uint8_t CONTROLLER_TARGET_COUNT = 3;
// Print each board's MAC with "info". Fill the STA MACs below for wireless use.
// Row 0: controller. Rows 1, 2, 3: targets 1, 2, 3. Do NOT use Bluetooth MACs.
constexpr uint8_t MACS[4][6] = {
  {0x10,0x20,0xBA,0x1D,0xF6,0xC4},
  {0x10,0x20,0xBA,0x10,0x54,0x80},
  {0x70,0x04,0x1D,0xAF,0x6C,0x38},
  {0x70,0x04,0x1D,0xAF,0x6C,0x7C}
};
constexpr uint8_t RADIO_CHANNEL = 1; // Same on all four boards; no Wi-Fi router.
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr bool OLED_ENABLED = true; // Auto-detect 0x3C/0x3D; absent OLED is OK.
constexpr int OLED_HEIGHT = 64;      // Documented SSD1306 128 x 64.
constexpr bool USE_INTERNAL_BUTTON_PULLUPS = true;
constexpr bool TIMING_MARKERS = true; // GPIO7/J7.4; leave unloaded except a 3.3V-compatible probe.
// Pull-ups permit testing before external resistors are fitted. They do NOT
// prove that the PCB's pull-up resistors are present or correctly soldered.
constexpr uint16_t RAPID_TRIALS = 20;
constexpr uint16_t SERVE_TRIALS = 10;
constexpr uint32_t RAPID_WINDOW_MS = 3000;
constexpr uint32_t BETWEEN_TRIALS_MS = 600;
constexpr uint32_t BUTTON_DEBOUNCE_MS = 25;
constexpr uint32_t ADC_SAMPLE_HZ = 20000;
constexpr uint16_t INITIAL_HIT_THRESHOLD = 200; // Raw 12-bit ADC counts; tune!
constexpr uint32_t HIT_LOCKOUT_MS = 200;
constexpr uint32_t QUIET_REARM_MS = 20;
constexpr uint32_t CALIBRATION_MS = 2000;
constexpr uint32_t RADIO_RETRY_MS = 80;
constexpr uint32_t RADIO_HEARTBEAT_MS = 250;
constexpr uint32_t RADIO_TIMEOUT_MS = 1500;
}
static_assert(Config::ROLE <= 2, "TT_APP_ROLE must be 0, 1 or 2");
static_assert(Config::TARGET_ID >= 1 && Config::TARGET_ID <= 3, "TARGET_ID must be 1..3");
static_assert(Config::CONTROLLER_TARGET_COUNT >= 1 && Config::CONTROLLER_TARGET_COUNT <= 3, "Target count must be 1..3");

// GPIO numbers verified against the supplied ESP32-S3 PCB, not the stale
// button pin numbers in the narrative design document.
namespace Pins {
constexpr int PIEZO_ADC = 1;  // ADC1_CH0, U1 pad39, TP8
constexpr int I2C_SDA = 4;    // J5.4
constexpr int I2C_SCL = 5;    // J5.3
constexpr int LED_GATE = 6;  // R7 -> Q1; external LED at J3
constexpr int MISS = 8;      // J6.4 -> switch -> J6.1 GND
constexpr int MODE = 9;      // J6.3
constexpr int START = 10;    // J6.2
constexpr int STATUS_LED = 11;
constexpr int DEBUG = 7;    // J7.4: toggles at detection (target/local) or valid radio hit reception (controller)
constexpr int UART_RX = 44;  // J4.3
constexpr int UART_TX = 43;  // J4.2
}
