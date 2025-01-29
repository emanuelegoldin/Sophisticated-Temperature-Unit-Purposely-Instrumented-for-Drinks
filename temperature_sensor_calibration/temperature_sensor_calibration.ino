#include <WiFi.h>
#include <time.h>
#include <esp_sleep.h>

#define DEBUG

#ifdef DEBUG
#define DEBUG_PRINT(x) Serial.print(x)
#define DEBUG_PRINTLN(x) Serial.println(x)
#else
#define DEBUG_PRINT(x)
#define DEBUG_PRINTLN(x)
#endif

const int reading_pin = 4;
const int voltage_pin = 3;
const int values[] = { 336098, 314553, 294524, 275897, 258563, 242427, 227398, 213394, 200339, 188163, 176803, 166198, 156294, 147042, 138393, 130306, 122741, 115661, 109032, 102824, 97006, 91553, 86439, 81641, 77138, 72911, 68940, 65209, 61703, 58405, 55304, 52385, 49638, 47050, 44613, 42317, 40151, 38110, 36184, 34366, 32651, 31031, 29500, 28054, 26687, 25395, 24172, 23016, 21921, 20885, 19903, 18973, 18092, 17257, 16465, 15714, 15001, 14324, 13682, 13073, 12493, 11943, 11420, 10923, 10450, 10000, 9572, 9165, 8777, 8408, 8056, 7721, 7402, 7097, 6807, 6530, 6266, 6014, 5774, 5544, 5325, 5116, 4916, 4724, 4542, 4367, 4200, 4040, 3887, 3741, 3601, 3467, 3339, 3216, 3098, 2985, 2877, 2773, 2674, 2579, 2487, 2399, 2315, 2234, 2157, 2082, 2011, 1942, 1876, 1813, 1752, 1693, 1637, 1582, 1530, 1480, 1432, 1385, 1341, 1298, 1256, 1216, 1178, 1141, 1105, 1070, 1037, 1005, 974, 945, 916, 888, 862, 836, 811, 787, 764, 741, 720, 699, 678, 659, 640, 622, 604, 587, 571, 555, 539, 524, 510, 496, 482, 469, 457, 444, 432, 421, 410, 399, 388, 378, 368, 359, 350, 341 };
const int value_length = 166;
const int temperature_offset = 40;

int min_measurement = INT_MAX;
int max_measurement = 0;
const int number_of_measurements = 50;
const int seconds_delay = 30;
const int resistor = 27400;

const char* groupid = 0;

// Wi-Fi access point
const char* ssid = "lpsd";
const char* pass = "lpsd2024";

// Permasense Server
char host[] = "pbl.permasense.uibk.ac.at";
const int port = 22504;

// NTP-Server und Zeitzone
const char* ntpServer = "0.at.pool.ntp.org";
const char* tz = "CET-1CEST,M3.5.0,M10.5.0/3";

RTC_DATA_ATTR bool initalized = false;

/******************************************
*               Calc Temp                 *
******************************************/
int find_index_of_next_lower_value(float resistor_value) {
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

  return max(right, 0);
}

float calculate_resistor(int measured_value, float total_voltage) {
  return measured_value * resistor / (total_voltage - measured_value);
}

float calculate_temperature_from_resistor_value(float resistor_value) {
  int index = find_index_of_next_lower_value(resistor_value);
  float v1 = values[index];
  float v2 = values[index + 1];
  return index + (v1 - resistor_value) / (v1 - v2) - temperature_offset;
}

/******************************************
*                 WiFi                    *
******************************************/
void connect_wifi() {
  WiFi.persistent(false);
  WiFi.setTxPower(WIFI_POWER_MINUS_1dBm);
  int status = WL_IDLE_STATUS;
  DEBUG_PRINT("Attempting to connect to WiFi: ");

  while (status != WL_CONNECTED) {
    DEBUG_PRINT(".");

    WiFi.begin(ssid, pass);
    status = WiFi.waitForConnectResult();
    delay(200);
  }
  DEBUG_PRINTLN("\nconnected to Wi-Fi.");
}

void disconnect_wifi() {
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

void send_data(const char* data) {

  WiFiClient client;
  // Establish Connection to the server
  DEBUG_PRINT("Connect to permasense server");
  while (!client.connect(host, port)) {
    DEBUG_PRINT(".");
    delay(500);
  }
  DEBUG_PRINTLN("\nSuccessfull connection.");

  // send data to the server
  DEBUG_PRINT("Sending data: ");
  DEBUG_PRINTLN(data);
  client.print(data);

  // close connection
  client.stop();
  DEBUG_PRINTLN("Connection to permasense server closed.");
}

/******************************************
*               Read sensor               *
******************************************/
float get_temperature() {
  int sum = 0;
  int voltage = 0;
  for (int i = 0; i < number_of_measurements; i++) {
    int measurement = analogRead(reading_pin);
    voltage = analogRead(voltage_pin);
    int current_resistance = calculate_resistor(measurement, voltage);
    min_measurement = min(min_measurement, current_resistance);
    max_measurement = max(max_measurement, current_resistance);
    sum += current_resistance;
  }
  float thermistor_value = (sum - min_measurement - max_measurement) * 1.0 / (number_of_measurements - 2);  // take into account the removed min and max
  float thermistor_offset = 32651 - thermistor_value;
  DEBUG_PRINT("Offset: ");
  DEBUG_PRINTLN(thermistor_offset);
  float lin_temperature = calculate_temperature_from_resistor_value(thermistor_value);
  pretty_print(voltage, thermistor_value, lin_temperature);
  return lin_temperature;
}

void pretty_print(int voltage, float resistor_value, float lin_temperature) {
  DEBUG_PRINT(voltage);
  DEBUG_PRINT(" - ");
  DEBUG_PRINT(resistor_value);
  DEBUG_PRINT(" - ");
  DEBUG_PRINTLN(lin_temperature);
}

String get_ISO_timestamp() {
    struct tm timeinfo;

  if (!initalized) {
    long start = millis();
    connect_wifi();

    DEBUG_PRINTLN("Initializing time");
    configTzTime(tz, ntpServer);

    while (!getLocalTime(&timeinfo)) {
      DEBUG_PRINTLN("Error retrieving time from server");
      continue;
    }
    initalized = true;
    time_t t = mktime(&timeinfo) - (millis() - start) / 1000;
    timeinfo = *localtime(&t);
  } else {
    setenv("TZ", tz, 1);
    tzset();
    getLocalTime(&timeinfo);
  }

  char timestamp[26];
  strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  String formattedISO = String(timestamp);
  if (formattedISO.length() > 22) {
    formattedISO = formattedISO.substring(0, 22) + ":" + formattedISO.substring(22);
  }
  return formattedISO;
}

/******************************************
*                 main                    *
******************************************/
void setup() {

#ifdef DEBUG
  Serial.begin(115200);
  delay(1000);
#endif

  pinMode(voltage_pin, INPUT);
  pinMode(reading_pin, INPUT);

  float lin_temperature = get_temperature();

  // Wi-Fi verbinden
  connect_wifi();

  // get Time
  String time_string = get_ISO_timestamp();

  String data = String(time_string) + ",0," + String(lin_temperature) + ",\n";
  send_data(data.c_str());

  disconnect_wifi();

  long sleep_time = micros() > seconds_delay * 1000000 ? 0 : seconds_delay * 1000000 - micros();
  esp_deep_sleep(sleep_time);
}

void loop() {}