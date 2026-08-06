// Main source file for the weather and NTP display project
// This program fetches weather data for multiple cities using an API and displays it on an OLED screen.
// It also synchronizes time using NTP and manages power for the Heltec ESP32 board.
// The program cycles through predefined cities and updates the display with current weather conditions.
// Locations can be changed by button press (PRG).
// WiFi credentials and API keys are stored securely in a separate header file.
// The display updates periodically to show the latest weather information.

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <heltec_unofficial.h> // Manages V3 OLED and power initialization
#include "MyCreds.h" // Contains API key and WiFi credentials

// NTP Server configurations
const char* ntpServer = "192.168.179.1"; // Fritzbox is NTP server in Guest WLAN

// Timezobe settings
const char* time_zone = "CET-1CEST,M3.5.0,M10.5.0/3";

// read values from include file
const char* apiKey = API_KEY;
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// setup display coordinates for weather information
const char* cities[] = {"Weiperfelden,DE", "Frankfurt,DE", "Reutlingen,DE", "Malente,DE"};
int currentCityIndex = 0;
int maxCities = sizeof(cities) / sizeof(cities[0]);
const char* city = cities[currentCityIndex];


// Structure to hold weather data
struct WeatherData {
  float tempCelsius;
  int humidity;
  int pressure;
  String sizeClouds;
  const char* weather;
  float windSpeed;
};

// Function to enable WiFi connection and display status on OLED
void enable_wifi() {
  // Establish WiFi Connection
  display.println("Connecting to WiFi...");
  display.println("SSID:" + String(ssid));
   WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    display.print(".");
    display.display();
    heltec_delay(500);
  }
  display.println("WiFi Connected!");
  String ipAddress = "IP: " + WiFi.localIP().toString();
  display.println(ipAddress);
  heltec_delay(2000); // Pause for 2 seconds
}



// Function to fetch weather data from OpenWeatherMap API for a given city
WeatherData Get_payload(String city) {
  WeatherData weatherData;

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://api.openweathermap.org/data/2.5/weather?q=" + String(city) + "&appid=" + String(apiKey) + "&units=metric";
    //
    // http://api.openweathermap.org/data/2.5/find?q=butzbach,DE&units=metric&mode=json&APPID=... 
    // returns something like that:
    // {"coord":{"lon":8.6712,"lat":50.4339},"weather":[{"id":803,"main":"Clouds","description":"broken clouds","icon":"04n"}],"base":"stations","main":{"temp":298.85,"feels_like":298.73,"temp_min":295.34,"temp_max":298.85,"pressure":1016,"humidity":48,"sea_level":1016,"grnd_level":988},"visibility":10000,"wind":{"speed":1.35,"deg":305,"gust":2.96},"clouds":{"all":74},"dt":1785960576,"sys":{"type":2,"id":2012565,"country":"DE","sunrise":1785902314,"sunset":1785956645},"timezone":7200,"id":2940512,"name":"Butzbach","cod":200}
    
    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString(); // Get_Wheater_Payload

      // Parse JSON and display weather data
      // Allocate a JsonDocument with a reasonable capacity
      // Adjust size if your JSON payload is larger.
      JsonDocument doc;
      DeserializationError error = deserializeJson(doc, payload);

      if (error) {
        Serial.print(F("deserializeJson() failed: "));
        Serial.println(error.f_str());
        http.end(); // Close the connection
        return weatherData; // Return empty structure in case of error
      }

    
      weatherData.tempCelsius = doc["main"]["temp"];
      weatherData.humidity = doc["main"]["humidity"];
      weatherData.pressure = doc["main"]["pressure"];
      weatherData.sizeClouds = String(doc["weather"][0]["description"].as<const char*>());
      weatherData.weather = doc["weather"][0]["main"].as<const char*>();
      weatherData.windSpeed = doc["wind"]["speed"];

      http.end(); // Close the connection
    } else {
      display.println("Error on HTTP request");
    }
  } else {
    display.println("WiFi not connected");
  }

  return weatherData;
}


// Function to update the OLED display with the latest weather data
void Update_Display(WeatherData weatherData) {
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Weather: " + String(city));
  display.drawString(0, 12, "Temp: " + String(weatherData.tempCelsius, 1) + " C");
  display.drawString(0, 22, "Humidity: " + String(weatherData.humidity) + " %");
  display.drawString(0, 32, "Pressure: " + String(weatherData.pressure) + " mbar");
  display.drawString(0, 42, "Wind Speed: " + String(weatherData.windSpeed, 1) + " m/s");
  display.drawString(0, 52, "Clouds: " + weatherData.sizeClouds);
  display.display();
}

// Function to handle button press and cycle through cities
void handleButtonPress() {
  
  currentCityIndex = (currentCityIndex + 1) % maxCities;
  city = cities[currentCityIndex];
  WeatherData weatherData = Get_payload(city);
  Update_Display(weatherData);
}

void read_NTP() {
  // Configure time synchronization with hardware timezone rendering
  configTzTime(time_zone, ntpServer, "pool.ntp.org");

  // Wait briefly for NTP adjustment to register locally
  struct tm timeinfo;
  while(!getLocalTime(&timeinfo)) {
    heltec_delay(200);
  }
}

void printLocalTime() {
  read_NTP(); // Ensure NTP time is read and synchronized
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)) {
    display.println("Time Error");
    return;
  }

    // Format and print Date (YYYY-MM-DD)
  char dateBuff[20];
  strftime(dateBuff, sizeof(dateBuff), "%d-%m-%Y", &timeinfo);
   // Format and print Time (HH:MM:SS)
  display.setTextAlignment(TEXT_ALIGN_CENTER);
  char timeBuff[20];
  strftime(timeBuff, sizeof(timeBuff), "%H:%M:%S", &timeinfo);
  display.setFont(ArialMT_Plain_24);
  display.drawString(64, 26, timeBuff);

  // Push buffer to the screen
  display.display();
}

// Main setup function
void setup() {
  // Initialize Heltec hardware (OLED, power management, etc.)
  heltec_ve(true); // IMPORTANT: HELTEC V3 has a power switch for the display, which must be enabled before initializing the display.
  heltec_setup();
  display.clear();
  display.setFont(ArialMT_Plain_10);
  //
  display.display();
 
  enable_wifi();
  // Fetch and display weather data for the initial city
  WeatherData weatherData = Get_payload(city);
  // Update the display with the fetched weather data
  Update_Display(weatherData);
}


// Main loop function
void loop() {
  heltec_loop(); // important to get the infos about keypress
  
// check for long press
  if (button.event(OVER(1500))) {
    display.clear();
    display.drawString(0, 0, "NTP-Time:");
    printLocalTime();
    display.display();
    heltec_delay(2000); // Wait for 2 seconds before returning to the main loop
  }

  // check for short press
  if (button.event(UNDER(1500))) {
     handleButtonPress();
  }
  // Wait for a short period before the next loop iteration
  heltec_delay(10); // Verhindert eine CPU-Überlastung

}


