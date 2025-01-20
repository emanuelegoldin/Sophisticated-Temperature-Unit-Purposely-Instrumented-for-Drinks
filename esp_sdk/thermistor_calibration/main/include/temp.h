#ifndef TEMP_H
#define TEMP_H

#include <stdlib.h>
#include <math.h>
#include <float.h>
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"	

#define RESISTOR            CONFIG_LPSD_RESISTOR
#define VOLTAGE             CONFIG_LPSD_VOLTAGE
#define MEASUREMENTS        CONFIG_LPSD_MEASUREMENTS
#define READING_PIN         ADC_CHANNEL_4 // GPIO4
#define VOLTAGE_PIN         ADC_CHANNEL_3 // GPIO3

#define A 30280.449270908655
#define B -0.05539113530083658
#define C 2444.501222070562
#define TEMP_OFFSET 40              // Index of values represent temperature; range -40 to 125

static const int values[] = {
    336098, 314553, 294524, 275897, 258563, 242427, 227398, 213394, 200339, 188163,
    176803, 166198, 156294, 147042, 138393, 130306, 122741, 115661, 109032, 102824,
    97006, 91553, 86439, 81641, 77138, 72911, 68940, 65209, 61703, 58405,
    55304, 52385, 49638, 47050, 44613, 42317, 40151, 38110, 36184, 34366,
    32651, 31031, 29500, 28054, 26687, 25395, 24172, 23016, 21921, 20885,
    19903, 18973, 18092, 17257, 16465, 15714, 15001, 14324, 13682, 13073,
    12493, 11943, 11420, 10923, 10450, 10000, 9572, 9165, 8777, 8408,
    8056, 7721, 7402, 7097, 6807, 6530, 6266, 6014, 5774, 5544,
    5325, 5116, 4916, 4724, 4542, 4367, 4200, 4040, 3887, 3741,
    3601, 3467, 3339, 3216, 3098, 2985, 2877, 2773, 2674, 2579,
    2487, 2399, 2315, 2234, 2157, 2082, 2011, 1942, 1876, 1813,
    1752, 1693, 1637, 1582, 1530, 1480, 1432, 1385, 1341, 1298,
    1256, 1216, 1178, 1141, 1105, 1070, 1037, 1005, 974, 945,
    916, 888, 862, 836, 811, 787, 764, 741, 720, 699,
    678, 659, 640, 622, 604, 587, 571, 555, 539, 524,
    510, 496, 482, 469, 457, 444, 432, 421, 410, 399,
    388, 378, 368, 359, 350, 341
};
static const int value_length = 166;

void adc_config();
float calculate_resistor(int measured_value, float voltage);
float calculate_temperature_from_resistor_value(float resistor_value);
float calculate_temperature(float resistor_value);
float n_measurements_avg();
char* print_temperature(float temperature);
void adc_cleanup();

#endif