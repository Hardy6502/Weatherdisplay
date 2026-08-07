// Main source file for the weather and NTP display project
// This program fetches weather data for multiple cities using an API and displays it on an OLED screen.
// It also synchronizes time using NTP and manages power for the Heltec ESP32 board.
// The program cycles through predefined cities and updates the display with current weather conditions.
// Locations can be changed by button press (PRG).
// WiFi credentials and API keys are stored securely in a separate header file.
// The display updates periodically to show the latest weather information.
// Recent changes include improved error handling and optimized display rendering.

#include <Arduino.h> // Core Arduino library for ESP32
#include <WiFi.h> // WiFi library for ESP32
#include <HTTPClient.h> // HTTP client library for making API requests
#include <ArduinoJson.h> // JSON parsing library for handling API responses
#include <heltec_unofficial.h> // Manages V3 OLED and power initialization
#include "MyCreds.h" // Contains API key and WiFi credentials

// NTP Server configurations
const char* ntpServer = "192.168.179.1"; // Fritzbox is NTP server in Guest WLAN

// Timezone settings
const char* time_zone = "CET-1CEST,M3.5.0,M10.5.0/3";

// read values from include file
const char* apiKey = API_KEY;
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// setup display coordinates for weather information
const char* cities[] = {"Weiperfelden,DE", "Frankfurt,DE", "Reutlingen,DE", "Malente,DE", "Bremen,DE"};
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
  display.setFont(ArialMT_Plain_10);
   display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.clear();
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
        display.clear();
        display.print(F("deserializeJson() failed: "));
        display.println(error.f_str());
        http.end(); // Close the connection
        return weatherData; // Return empty structure in case of error
      }
    
      weatherData.tempCelsius = doc["main"]["temp"]; // Extract temperature in Celsius
      weatherData.humidity = doc["main"]["humidity"]; // Extract humidity percentage
      weatherData.pressure = doc["main"]["pressure"]; // Extract atmospheric pressure in hPa
      weatherData.sizeClouds = String(doc["weather"][0]["description"].as<const char*>()); // Extract weather description
      weatherData.weather = doc["weather"][0]["main"].as<const char*>(); // Extract main weather condition (e.g., Clear, Clouds, Rain)
      weatherData.windSpeed = doc["wind"]["speed"]; // Extract wind speed in m/s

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
   display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.drawString(0, 0, "Weather: " + String(city)); // Display the city name
  display.drawString(0, 12, "Temp: " + String(weatherData.tempCelsius, 1) + " C"); // Display temperature
  display.drawString(0, 22, "Humidity: " + String(weatherData.humidity) + " %"); // Display humidity
  display.drawString(0, 32, "Pressure: " + String(weatherData.pressure) + " hPa"); // Display pressure
  display.drawString(0, 42, "Wind Speed: " + String(weatherData.windSpeed, 1) + " m/s"); // Display wind speed
  display.drawString(0, 52, "Clouds: " + weatherData.sizeClouds); // Display cloud description  
  display.display(); // Update the OLED display with the new content
}

// Function to handle button press and cycle through cities
void handleButtonPress() {
  
  currentCityIndex = (currentCityIndex + 1) % maxCities; // Cycle through cities
  city = cities[currentCityIndex]; // Update the current city based on the button press
  WeatherData weatherData = Get_payload(city); // Fetch weather data for the new city
  Update_Display(weatherData); // Update the OLED display with the new weather data
}

void read_NTP() {
  // Configure time synchronization with hardware timezone rendering
  configTzTime(time_zone, ntpServer, "pool.ntp.org"); //

  // Wait briefly for NTP adjustment to register locally
  struct tm timeinfo; // Structure to hold local time information
  while(!getLocalTime(&timeinfo)) { // Attempt to get local time
    display.println("Failed to obtain time from NTP server. Retrying..."); 
    heltec_delay(200);
  }
}

void printLocalTime() {
  read_NTP(); // Ensure NTP time is read and synchronized
  struct tm timeinfo; // Structure to hold local time information
  if(!getLocalTime(&timeinfo)) { // Attempt to get local time
    display.println("Time Error"); // If unsuccessful, display an error message
    return;
  }

  char dateBuff[20]; // Buffer to hold formatted date string
  char timeBuff[20]; // Buffer to hold formatted time string
  strftime(dateBuff, sizeof(dateBuff), "%d.%m.%Y", &timeinfo);  // Format and print Date (DD.MM.YYYY)
  strftime(timeBuff, sizeof(timeBuff), "%H:%M:%S", &timeinfo); // Format and print Time (HH:MM:SS)

  float local_temp = heltec_temperature(); 
  // Get the local temperature from the Heltec board's internal sensor

  display.clear(); // Clear the display buffer
  display.setFont(ArialMT_Plain_10); // Set font for the display
  display.setTextAlignment(TEXT_ALIGN_LEFT); // Set text alignment to left for the initial lines
  display.drawString(0, 0, "NTP-Time:"); // Display the label for NTP time
  display.drawString(64, 0, "Temp: " + String((local_temp - 32) * 5 / 9, 1) + " C"); // Display the local temperature with one decimal place
  display.setTextAlignment(TEXT_ALIGN_CENTER); // Change text alignment to center for the date and time7  
  
  display.drawString(64, 12, dateBuff); // Display the formatted date at the center of the display
  display.setFont(ArialMT_Plain_24); // Set a larger font for the time display
  display.drawString(64, 26, timeBuff); // Display the formatted time at the center of the display
  display.display(); // Update the OLED display with the new content
}

// Main setup function
void setup() {
  // Initialize Heltec hardware (OLED, power management, etc.)
  heltec_ve(true); // IMPORTANT: HELTEC V3 has a power switch for the display, which must be enabled before initializing the display.
  heltec_setup(); // Initialize Heltec library (sets up serial port and display)
  display.clear(); 
  display.setFont(ArialMT_Plain_10);
  //
  display.display();
 
  enable_wifi(); // Establish WiFi connection and display status on OLED
  // Fetch and display weather data for the initial city
  WeatherData weatherData = Get_payload(city); // Fetch weather data for the initial city
  // Update the display with the fetched weather data
  Update_Display(weatherData); // Update the OLED display with the latest weather data
}


// Main loop function
void loop() {
  heltec_loop(); // important to get the infos about keypress
  
// check for long press
  if (button.event(OVER(1500))) { // Long press detected, display NTP time
    display.clear();
    display.setFont(ArialMT_Plain_10);
    display.setTextAlignment(TEXT_ALIGN_CENTER);
    display.drawString(0, 0, "NTP-Time:");
    printLocalTime();
    display.display();
    heltec_delay(5000); // Display NTP time for 5 seconds
     handleButtonPress(); // Return to the main loop and update the display with the next city
  }

  // check for short press
  if (button.event(UNDER(1500))) { // Short press detected, cycle through cities and update display
     handleButtonPress();
  }
  // Wait for a short period before the next loop iteration
  heltec_delay(10); //

}


