#include "temp.h"

static int find_index_of_next_lower_value(float resistor_value)
 {
  int left = 0;
  int right = value_length - 1;

  while (left <= right) {
    int mid = (right + left) / 2;

    if (values[mid] > resistor_value) {
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }
  return fmax(right, 0);
}

void adc_config()
{
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(READING_PIN, ADC_ATTEN_DB_11);
    adc1_config_channel_atten(VOLTAGE_PIN, ADC_ATTEN_DB_11);

}

float calculate_resistor(int measured_value, float voltage)
{
    return measured_value * RESISTOR / (voltage - measured_value);
}

float calculate_temperature(float resistor_value)
{
    double a = 30280.449270908655;
    double b = -0.05539113530083658;
    double c = 2444.501222070562;
    return log((resistor_value - c) / a) / b;
}

float n_measurements_avg()
{
    float sum = 0;
    float min_measurement = FLT_MAX;
    float max_measurement = 0;

    for (int i = 0; i < MEASUREMENTS; i++) {
        int measurement = adc1_get_raw(READING_PIN);
        int voltage = adc1_get_raw(VOLTAGE_PIN);
        float current_resistance = calculate_resistor(measurement, voltage);
        min_measurement = fmin(min_measurement, current_resistance);
        max_measurement = fmax(max_measurement, current_resistance);
        sum += current_resistance;
    }

    float thermistor_value = (sum - min_measurement - max_measurement) / (MEASUREMENTS - 2);
    return calculate_temperature_from_resistor_value(thermistor_value);
}

char *print_temperature(float temperature)
{
    char* buffer = (char*)malloc(20 * sizeof(char));
    if (buffer != NULL) {
        sprintf(buffer, "Temp: %.2f", temperature);
    }
    return buffer;
}

float calculate_temperature_from_resistor_value(float resistor_value)
{
    int index = find_index_of_next_lower_value(resistor_value);
    float v1 = values[index];
    float v2 = values[index + 1];
    return index + (v1 - resistor_value) / (v1 - v2) - TEMP_OFFSET;
}