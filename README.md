# Weather and NTP Display Project

## Overview
This project is designed to fetch weather data for multiple cities using an API and display it on an OLED screen. It also synchronizes time using NTP and manages power for the Heltec ESP32 board. The program cycles through predefined cities and updates the display with current weather conditions.

### Button Press Rules:
- **Short press (PRG)**: Cycle through cities.
- **Long press (PRG)**: Toggle between weather display and NTP time display.
- **Triple click (PRG)**: Show copyright information.

### Recent Updates
- Improved error handling for API requests and display rendering.
- Optimized display rendering for better performance.


## Features
- Fetches weather data from an API for multiple cities.
- Displays weather information on an OLED screen.
- Synchronizes time&date using NTP.
- Manages power for the Heltec ESP32 board.
- Allows changing locations via short button press (PRG).
- Displays the value of the internal Temp-Sensor of the HELTEC V3-Board

## External Libraries
The following libraries are required for this project:
- `Arduino.h`: Core Arduino library for ESP32.
- `WiFi.h`: For connecting to WiFi networks.
- `HTTPClient.h`: For making HTTP requests to fetch weather data.
- `ArduinoJson.h`: For parsing JSON responses from the weather API.
- `heltec_unofficial.h`: For managing the OLED display and power initialization on the Heltec ESP32 board.
- `cmath`: Math library for calculations.

## OpenWeatherMap API
This project uses the OpenWeatherMap API to fetch weather data. You need to sign up for an API key at [OpenWeatherMap](https://openweathermap.org/) and include it in the `MyCreds.h` file.

### API Response Structure
The OpenWeatherMap API returns weather data in JSON format. Below is an example of the structure of the JSON response:

```json
{
  "coord": {
    "lon": -0.13,
    "lat": 51.51
  },
  "weather": [
    {
      "id": 300,
      "main": "Drizzle",
      "description": "light intensity drizzle",
      "icon": "09d"
    }
  ],
  "base": "stations",
  "main": {
    "temp": 280.32,
    "pressure": 1012,
    "humidity": 81,
    "temp_min": 279.15,
    "temp_max": 281.15
  },
  "visibility": 10000,
  "wind": {
    "speed": 4.1,
    "deg": 80
  },
  "clouds": {
    "all": 90
  },
  "dt": 1485789600,
  "sys": {
    "type": 1,
    "id": 5091,
    "message": 0.0103,
    "country": "GB",
    "sunrise": 1485762037,
    "sunset": 1485794875
  },
  "id": 2643743,
  "name": "London",
  "cod": 200
}
```

For more details, refer to the [OpenWeatherMap API Documentation](https://openweathermap.org/current).

## Setup

### Installing Required Libraries
To install the required libraries for this project, follow these steps:

1. **Using PlatformIO CLI**:
   - Open a terminal in your project directory.
   - Run the following command to install the libraries:
     ```bash
     pio lib install
     ```
   - This command will automatically install all the libraries listed in the `platformio.ini` file.

2. **Manually Adding Libraries to `platformio.ini`**:
   - Open the `platformio.ini` file in your project directory.
   - Add the following lines to the file to specify the required libraries:
     ```ini
     lib_deps =
         WiFi
         HTTPClient
         bblanchon/ArduinoJson
         heltec_unofficial
     ```
   - Save the file and run the `pio lib install` command to install the libraries.

### Configuring WiFi and API Credentials
To configure the WiFi and API credentials for this project, follow these steps:

1. **Create the `MyCreds.h` File**:
   - Navigate to the `lib/MyCreds/` directory in your project.
   - Create a new file named `MyCreds.h`.

2. **Add Credentials to `MyCreds.h`**:
   - Open the `MyCreds.h` file in a text editor.
   - Add your WiFi credentials and API key to the file as follows:
     ```cpp
     #define WIFI_SSID "your_wifi_ssid"
     #define WIFI_PASSWORD "your_wifi_password"
     #define API_KEY "your_api_key"
     ```
   - Replace `your_wifi_ssid`, `your_wifi_password`, and `your_api_key` with your actual WiFi SSID, WiFi password, and OpenWeatherMap API key, respectively.

3. **Save the File**:
   - Save the `MyCreds.h` file and ensure it is included in your project.

### Building and Uploading the Project
To build and upload the project to your Heltec ESP32 board, follow these steps:

1. **Build the Project**:
   - Open a terminal in your project directory.
   - Run the following command to build the project:
     ```bash
     pio run
     ```

2. **Upload the Project**:
   - After successfully building the project, run the following command to upload it to your Heltec ESP32 board:
     ```bash
     pio run --target upload
     ```

3. **Monitor the Output**:
   - Open the Serial Monitor in PlatformIO to monitor the output from your Heltec ESP32 board.
   - Ensure that the board is connected to your computer and the correct serial port is selected.

3. **Build and Upload**:
   - Use PlatformIO to build and upload the project to your Heltec ESP32 board.

## Usage
- The program will automatically fetch weather data for the predefined cities and display it on the OLED screen.
- Press the PRG button to cycle through the cities.
- The display updates periodically to show the latest weather information.

## License
This project is licensed under the MIT License. See the LICENSE file for details. 