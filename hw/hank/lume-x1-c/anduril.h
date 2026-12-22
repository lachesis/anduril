// Hank Emisar/Noctigon Lume-X1-C config options for Anduril
// Copyright (C) 2017-2026 Selene ToyKeeper
//               2022-2024 Loneoceans
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// For flashlights using the Loneoceans Lume-X1-C boost driver (AVR32DD20)
// - Same firmware for 6V, 9V, or 12V configs

#define HWDEF_H  hank/lume-x1-c/hwdef.h
#define USE_AW2016
#include "hank/anduril.h"


//***************************************
//**    RAMP TABLE AND OPERATIONS      **
//***************************************

#define RAMP_SIZE 170

// top level for each "gear": 3 5 / 39 50 / 125 150

// Lachesis customization ... 25 firefly levels instead of 5
//   ./bin/level_calc.py 5.2 1 20 7135 1 0.001 0.1 --pwm 100
//   but then some manual tweaks
// levels 1 to 5:
//   ./bin/level_calc.py 5.2 1 5 7135 100 0.01 0.1 --pwm 2500
//   (with the last 2 values divided to fit)
#define PWM1_LEVELS_LOW \
         0,1,2,3,4,5,7,9,12,15,19,23,28,35,42,50,60,72,85, \
         100, 200, 359, 790, 588,1023
#define PWM2_LEVELS_LOW \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V10, V10, V10, V25, V25

// levels 6 to 50:
//   ./bin/dac-scale.py 716 1023 $( ./bin/level_calc.py 4.55 1 145 7135 25 0.2 3000 --pwm 260000 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_MED \
          17,  20,  24,  28,  33,  39,  46,  53,  62,  72,  83,  96, 110, 126, 144, 163, 185, 209, 235, 265, 296, 331, 369, 410, 455, 504, 556, 613, 674, 741, 812, 888, 970, \
         433, 471, 512, 556, 603, 652, 705, 762, 821, 884, 951,1023
#define PWM2_LEVELS_MED \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

// levels 51 to 150:
//   ./bin/dac-scale.py -g 1 -d 1023 -m 1023 $( ./bin/level_calc.py 9 1 100 7135 27 30 1700 --pwm 2410 | grep PWM1 | cut -d : -f 2- )
#define PWM1_LEVELS_HIGH \
          26,  29,  31,  33,  36,  39,  41,  45,  48,  51,  54,  58,  61,  65,  69,  74,  78,  82,  87,  92,  97, 103, 108, 114, 120, 126, 133, 139, 147, 154, 162, 170, 178, 186, 195, 205, 214, 224, 235, 246, 257, 268, 281, 293, 306, 320, 334, 348, 363, 379, 395, 412, 429, 447, 466, 485, 505, 526, 547, 569, 592, 616, 640, 666, 692, 719, 747, 776, 806, 837, 869, 902, 937, 972,1008, \
         428, 444, 460, 477, 495, 513, 531, 551, 570, 591, 612, 634, 656, 680, 703, 728, 753, 779, 806, 834, 863, 892, 922, 953, 986
#define PWM2_LEVELS_HIGH \
         V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, V10, \
         V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25, V25

#define PWM1_LEVELS \
        PWM1_LEVELS_LOW, \
        PWM1_LEVELS_MED, \
        PWM1_LEVELS_HIGH
#define PWM2_LEVELS \
        PWM2_LEVELS_LOW, \
        PWM2_LEVELS_MED, \
        PWM2_LEVELS_HIGH

// RGB aux ramp
// ./bin/level_calc.py 1.6 1 170 7135 2 0.01 60 --pwm 255
#define PWM3_LEVELS \
        2,2,3,3,3,3,4,4,5,5,6,6,6,7,8,8,9,9,10,11,11,12,13,13,14,15,16,16,17,18,19,20,21,22,22,23,24,25,26,27,28,29,30,31,32,33,35,36,37,38,39,40,41,43,44,45,46,47,49,50,51,52,54,55,56,58,59,60,62,63,65,66,67,69,70,72,73,75,76,78,79,81,82,84,85,87,89,90,92,93,95,97,98,100,102,103,105,107,108,110,112,114,115,117,119,121,123,124,126,128,130,132,134,135,137,139,141,143,145,147,149,151,153,155,157,159,161,163,165,167,169,171,173,175,177,179,181,183,185,187,189,192,194,196,198,200,202,205,207,209,211,213,216,218,220,222,225,227,229,232,234,236,239,241,243,246,248,250,253,255

#define LED_PATH1_PIN_LEVEL_MIN   1
#define LED_PATH2_PIN_LEVEL_MIN   (6+20)
#define LED_PATH3_PIN_LEVEL_MIN  (51+20)

#define HALFSPEED_LEVEL     (20+20)
#define QUARTERSPEED_LEVEL  (10+20)

#define DEFAULT_LEVEL  (50+20)  // highest "medium gear" level
#define MAX_1x7135     (50+20)  // about 30 - 40 lm

#define RAMP_SMOOTH_FLOOR    7    // Lachesis: lowest visibly usable level (1-6 invisible)
#define RAMP_SMOOTH_CEIL   (130+20)

// 10 30 [50] 70 90 110 130
#define RAMP_DISCRETE_FLOOR   (10+20)
#define RAMP_DISCRETE_CEIL    (130+20)
#define RAMP_DISCRETE_STEPS    7

// 10 35 [60] 85 110
#define SIMPLE_UI_FLOOR   (10+20)
#define SIMPLE_UI_CEIL    (110+20)  // about ~12W
#define SIMPLE_UI_STEPS    5

// don't blink mid-ramp
#undef BLINK_AT_RAMP_MIDDLE

//***************************************
//**       THERMAL SETTINGS            **
//***************************************

// stop panicking at 6W (not sure of this numbers yet since it depends on the host..)
#define THERM_FASTER_LEVEL  (100+20)  // about 6W
#define MIN_THERM_STEPDOWN  70        // similar to single amc7135 in a 3V light

//***************************************
//**       AUX LEDs and MISC           **
//***************************************

// this light has three aux LED channels: R, G, B
// (and some builds tie these also to a RGB side button)
#define USE_AUX_THRESHOLD_CONFIG
#define USE_SMOOTH_POVD
#define USE_AUXRGB_LEDS_WHILE_ON  25

// show each channel while it scroll by in the menu
#define USE_CONFIG_COLORS

// blink numbers on the main LEDs by default (but allow user to change it)
#define DEFAULT_BLINK_CHANNEL  CM_MAIN
#define BLINK_BRIGHTNESS 40
#define BLINK_ONCE_TIME 16  // longer blink, since the boost driver is slow

// use aux red + aux blue for police strobe
#define USE_POLICE_COLOR_STROBE_MODE
#define POLICE_STROBE_USES_AUX
#define POLICE_COLOR_STROBE_CH1        CM_AUXRED
#define POLICE_COLOR_STROBE_CH2        CM_AUXBLU


// Misc

#define PARTY_STROBE_ONTIME 1  // slow down party strobe
#define STROBE_OFF_LEVEL 1  // keep the regulator chip on between pulses

// smoother candle mode with bigger oscillations
#define CANDLE_AMPLITUDE 45  // default 25

// avr32dd20 has enough space to smooth out voltage readings
#define USE_VOLTAGE_LOWPASS

// enable long-blink as negative sign
#define USE_LONG_BLINK_FOR_NEGATIVE_SIGN

// Lachesis customization - off means off for aux LEDs
#ifdef RGB_LED_OFF_DEFAULT
#undef RGB_LED_OFF_DEFAULT
#endif
#define RGB_LED_OFF_DEFAULT auxrgb_cfg_byte(aux_off_e, aux_rgb_voltage_e)

// Lachesis customization - no button/aux LED while main LEDs are on
#ifdef DEFAULT_AUX_WHILE_ON
#undef DEFAULT_AUX_WHILE_ON
#endif
#define DEFAULT_AUX_WHILE_ON 0b00

// Lachesis customization - ramp at 1/2 speed to enjoy the low modes more
#define DEFAULT_RAMP_SPEED 2

// Lachesis customization - lockout momentary uses the original ramp minimum
// (original RAMP_SMOOTH_FLOOR was level 4; ramp grew by 20 firefly levels)
#define LOCKOUT_MOON_LEVEL (4+20)

