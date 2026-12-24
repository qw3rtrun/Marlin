/**
 * Marlin 3D Printer Firmware
 * Copyright (c) 2026 MarlinFirmware [https://github.com/MarlinFirmware/Marlin]
 *
 * Based on Sprinter and grbl.
 * Copyright (c) 2011 Camiel Gubbels / Erik van der Zalm
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

/**
 * EasyThreeD ET4000+ (STM32F103RCT6), derived from MKS Robin Lite V1.1
 * Based on pins_MKS_ROBIN_LITE.h and the ET4000+ drawing (ET4000+.pdf)
 *
 * NOTE: Some boards sold as ET4000+ have an AT32 chip. Those need a different build.
 *       Read the marking on the main chip before flashing.
 */

#include "env_validate.h"

#if HAS_MULTI_HOTEND || E_STEPPERS > 1
  #error "ET4000+ only supports 1 hotend / E stepper."
#endif

#ifndef BOARD_INFO_NAME
  #define BOARD_INFO_NAME "ET4000+"
#endif

// The USB port goes through a CH340 on USART1. PA11 and PA12 are used for other things.
#define BOARD_NO_NATIVE_USB

#define DISABLE_JTAG                              // Frees PA15, PB3 and PB4. SWD still works

//
// EEPROM
//
#if NO_EEPROM_SELECTED
  #define I2C_EEPROM                              // AT24Cxx
  #define MARLIN_EEPROM_SIZE              0x800U  // 2K (24C16)
#endif

//
// Servos
//
#ifndef SERVO0_PIN
  #define SERVO0_PIN                 EXP1_13_PIN  // 3DTouch control wire
#endif

//
// Limit Switches
//
#define X_STOP_PIN                          PC13
#define Y_STOP_PIN                          PC0
#define Z_MIN_PIN                           PC12  // "Z-" port. Also the 3DTouch signal
#define Z_MAX_PIN                           PB9   // "Z+" port

#ifndef FIL_RUNOUT_PIN
  #define FIL_RUNOUT_PIN                    PB8   // "MT_DET" port
#endif

//
// Steppers
//
#define X_STEP_PIN                          PC6
#define X_DIR_PIN                           PB12
#define X_ENABLE_PIN                        PB10

#define Y_STEP_PIN                          PB11
#define Y_DIR_PIN                           PB2
#define Y_ENABLE_PIN                        PB10

#define Z_STEP_PIN                          PB1
#define Z_DIR_PIN                           PC5
#define Z_ENABLE_PIN                        PB10

#define E0_STEP_PIN                         PC4
#define E0_DIR_PIN                          PA5
#define E0_ENABLE_PIN                       PA4

//
// Motor current. X and Y share one setting
//
#define MOTOR_CURRENT_PWM_XY_PIN            PB0
#define MOTOR_CURRENT_PWM_Z_PIN             PA7
#define MOTOR_CURRENT_PWM_E_PIN             PA6
#define MOTOR_CURRENT_PWM_RANGE (65535/10/3.3)    // (255 * (1000mA / 65535)) * 257 = 1000 is equal 1.6v Vref in turn equal 1Amp
#define DEFAULT_PWM_MOTOR_CURRENT { 1250, 750, 750 } // XY, Z, E. Same as pins_MKS_ROBIN_LITE.h

//
// Heaters / Fans
//
#define HEATER_0_PIN                        PC9
#define HEATER_BED_PIN                      PC8
#define FAN0_PIN                            PA8   // "FAN1". "FAN2" is always on

//
// Temperature Sensors
//
#define TEMP_BED_PIN                        PA1
#define TEMP_0_PIN                          PA0

/**
 * EXP1, numbered as in the ET4000+ drawing.
 * Seen from above with the power input at the bottom left:
 *                      -----
 *                 5V |  2  1 | PC3
 *              RESET |  4  3 | PC2
 *                PB4 |  6  5 | PB3
 *                PB5 |  8  7   PC1    (key notch on this side)
 *   (SD MOSI)   PB15 | 10  9 | PB13  (SD SCK)
 *               3.3V | 12 11 | GND
 *                PD2 | 14 13 | PA11
 *                      -----
 * Ribbon cable plugs number these pins differently, so go by position.
 */
#define EXP1_01_PIN                         PC3
#define EXP1_02_PIN                         -1    // 5V
#define EXP1_03_PIN                         PC2
#define EXP1_04_PIN                         -1    // RESET
#define EXP1_05_PIN                         PB3
#define EXP1_06_PIN                         PB4
#define EXP1_07_PIN                         PC1
#define EXP1_08_PIN                         PB5
#define EXP1_09_PIN                         PB13  // Shared with the SD card
#define EXP1_10_PIN                         PB15  // Shared with the SD card
#define EXP1_11_PIN                         -1    // GND
#define EXP1_12_PIN                         -1    // 3.3V
#define EXP1_13_PIN                         PA11
#define EXP1_14_PIN                         PD2

//
// LCD / Controller
//
#if HAS_WIRED_LCD

  #define BTN_EN1                    EXP1_08_PIN  // Encoder A (CLK)
  #define BTN_EN2                    EXP1_06_PIN  // Encoder B (DT)

  #if ANY(K3D_242_OLED_CONTROLLER, MKS_12864OLED, MKS_12864OLED_SSD1306)

    // SPI OLED and encoder, wired as on the Novis3d one-sided adapter board.
    // Software SPI on its own pins, so it never touches the SD card bus. No beeper.
    #define BTN_ENC                  EXP1_14_PIN  // Encoder button (SW)
    #define DOGLCD_SCK               EXP1_01_PIN  // OLED CLK (SCL, D0)
    #define DOGLCD_MOSI              EXP1_03_PIN  // OLED MOSI (SDA, D1)
    #define DOGLCD_CS                EXP1_07_PIN  // OLED CS
    #define DOGLCD_A0                EXP1_05_PIN  // OLED DC
    #define LCD_PINS_DC                DOGLCD_A0
    #define LCD_RESET_PIN                   -1    // OLED RES goes to EXP1 pin 4 (board reset)

    // Marlin also compiles its I2C OLED driver for this display type and needs these names.
    // The display runs on software SPI, so that driver is never called.
    #define DOGLCD_SCL_PIN            DOGLCD_SCK
    #define DOGLCD_SDA_PIN           DOGLCD_MOSI

  #elif ENABLED(MKS_MINI_12864)

    // MKS MINI12864 V1 / V2. Uses the SD card's bus and different wiring from the OLED.
    #define BEEPER_PIN               EXP1_14_PIN
    #define BTN_ENC                  EXP1_05_PIN
    #define DOGLCD_A0                EXP1_07_PIN
    #define DOGLCD_CS                EXP1_03_PIN
    #define DOGLCD_SCK               EXP1_09_PIN
    #define DOGLCD_MOSI              EXP1_10_PIN
    #define LCD_BACKLIGHT_PIN               -1
    #define LCD_RESET_PIN                   -1

  #else
    #error "This display has no pin assignments in pins_ET4000_PLUS.h yet."
  #endif

#endif // HAS_WIRED_LCD

//
// SD Card
//
#define SD_DETECT_PIN                       PC10
#define SPI_DEVICE                             2
#define SD_SCK_PIN                          PB13
#define SD_MISO_PIN                         PB14
#define SD_MOSI_PIN                         PB15
#define SD_SS_PIN                           PA15
