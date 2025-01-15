#include <math.h>
#include <float.h>
#include <WiFi.h>
#include <time.h>
#include <esp_sleep.h>

const int reading_pin = 4;
const int voltage_pin = 3;
const int values[] = { 336098, 314553, 294524, 275897, 258563, 242427, 227398, 213394, 200339, 188163, 176803, 166198, 156294, 147042, 138393, 130306, 122741, 115661, 109032, 102824, 97006, 91553, 86439, 81641, 77138, 72911, 68940, 65209, 61703, 58405, 55304, 52385, 49638, 47050, 44613, 42317, 40151, 38110, 36184, 34366, 32651, 31031, 29500, 28054, 26687, 25395, 24172, 23016, 21921, 20885, 19903, 18973, 18092, 17257, 16465, 15714, 15001, 14324, 13682, 13073, 12493, 11943, 11420, 10923, 10450, 10000, 9572, 9165, 8777, 8408, 8056, 7721, 7402, 7097, 6807, 6530, 6266, 6014, 5774, 5544, 5325, 5116, 4916, 4724, 4542, 4367, 4200, 4040, 3887, 3741, 3601, 3467, 3339, 3216, 3098, 2985, 2877, 2773, 2674, 2579, 2487, 2399, 2315, 2234, 2157, 2082, 2011, 1942, 1876, 1813, 1752, 1693, 1637, 1582, 1530, 1480, 1432, 1385, 1341, 1298, 1256, 1216, 1178, 1141, 1105, 1070, 1037, 1005, 974, 945, 916, 888, 862, 836, 811, 787, 764, 741, 720, 699, 678, 659, 640, 622, 604, 587, 571, 555, 539, 524, 510, 496, 482, 469, 457, 444, 432, 421, 410, 399, 388, 378, 368, 359, 350, 341 };
const int value_length = 166;
const int temperature_offset = 40;
double min_measurement = DBL_MAX;
double max_measurement = 0;
int number_of_measurements = 20;
int voltage = 3312;
int seconds_delay = 30;

const char* groupid = 0;

// Wi-Fi access point
const char* ssid = "lpsd";
const char* pass = "lpsd2024";

// Permasense Server
char host[] = "pbl.permasense.uibk.ac.at";
const int port = 22504;
WiFiClient client;

// NTP-Server und Zeitzone
const char* ntpServer = "at.pool.ntp.org";
const long gmtOffset_sec = 3600;
const int daylightOffset_sec = 0;

bool initalized = false;

/******************************************
*               Calc Temp                 *
******************************************/

int find_index_of_next_lower_value(double resistor_value) {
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

double calculate_resistor(int measured_value, double total_voltage) {
  double systemresistance = 0;
  double resistor_value = 10000 + systemresistance;
  return measured_value * resistor_value / (total_voltage - measured_value);
}

double calculate_temperature(double resistorValue) {
  double a = 30280.449270908655;
  double b = -0.05539113530083658;
  double c = 2444.501222070562;
  return log((resistorValue - c) / a) / b;
}

double calculate_temperature_from_resistor_value(double resistor_value) {
  int index = find_index_of_next_lower_value(resistor_value);
  double v1 = values[index];
  double v2 = values[index + 1];
  return index + (v1 - resistor_value) / (v1 - v2) - temperature_offset;
}

/******************************************
*                 WiFi                    *
******************************************/

void connect_wifi(){
  WiFi.persistent(false);
  int reconnects = 0;
  int status = WL_IDLE_STATUS;
  Serial.print("Attempting to connect to WiFi: ");
  
  while (status != WL_CONNECTED) {
    Serial.print(".");
    WiFi.begin(ssid, pass);
    status = WiFi.waitForConnectResult();

    delay(1000);
  }
  Serial.println("\n connected to Wi-Fi.");
}

void disconnect_wifi(){
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
}

void send_data(const char* data) {
  // Verbindung zum Server herstellen
  Serial.print("Connect to permasense server");
  while (!client.connect(host, port)) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nSuccessfull connection.");
  // Daten senden
  Serial.print("Sending data: ");
  Serial.println(data);
  client.print(data);

  // Warten, damit der Server die Daten empfangen kann
  delay(1000);

  // Verbindung schließen
  client.stop();
  Serial.println("Connection to permasense server closed.");
}

void print_local_time() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Fehler beim Abrufen der Zeit");
    return;
  }
  Serial.println(&timeinfo, "%Y-%m-%d %H:%M:%S%z");
}

/******************************************
*               Read sensor               *
******************************************/

double get_readings(){
  double sum = 0;
  for (int i = 0; i < number_of_measurements; i++) {
    int measurement = analogRead(reading_pin);
    voltage = analogRead(voltage_pin);
    double current_resistance = calculate_resistor(measurement, voltage);
    min_measurement = min(min_measurement, current_resistance);
    max_measurement = max(max_measurement, current_resistance);
    sum += current_resistance;
  }
  return sum - min_measurement - max_measurement;
}

void preatty_print(int voltage, double resistor_value, double exp_temperature, double lin_temperature){
  Serial.print(voltage);  //soll: 32651 ist: 31850 at 0°C
  Serial.print(" - ");
  Serial.print(resistor_value);  //soll: 32651 ist: 31850 at 0°C
  Serial.print(" - ");
  Serial.print(exp_temperature);
  Serial.print(" - ");
  Serial.println(lin_temperature);
}

/******************************************
*                 main                    *
******************************************/

void setup() {

  Serial.begin(115200);
  delay(1000);

  // Wi-Fi verbinden
  connect_wifi();

  // NTP initialisieren
  struct tm timeinfo;
  if (!initalized) {
    Serial.println("Initializing");
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    
    if (!getLocalTime(&timeinfo)) {
      Serial.println("Fehler beim Abrufen der Zeit");
      return;
    }
    initalized = true;
  }
  print_local_time();

  pinMode(voltage_pin, INPUT);
  pinMode(reading_pin, INPUT);
  double read_values = get_readings();
  double resistor_value = read_values / (number_of_measurements - 2);  // take into account the removed min and max
  double exp_temperature = calculate_temperature(resistor_value);
  double lin_temperature = calculate_temperature_from_resistor_value(resistor_value);
  preatty_print(voltage, resistor_value, exp_temperature, lin_temperature);

  char timestamp[100];

  strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  Serial.println(timestamp);

  String data = String(timestamp)+",0,"+String(lin_temperature)+",\n";
  send_data(data.c_str());

  disconnect_wifi();

  esp_sleep_enable_timer_wakeup(seconds_delay * 1000000 - micros());
  esp_deep_sleep_start();
}

void loop(){}