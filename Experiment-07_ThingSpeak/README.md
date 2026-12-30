# Experiment 07: Integrate ESP32 with ThingSpeak for Cloud-Based Sensor Data Logging and Visualization

## Lab Outcome

**LO4:** Apply cloud integration concepts for data logging, monitoring, visualization, and remote control in IoT applications using ESP32.

## Aim

To interface the DHT11 temperature and humidity sensor with the ESP32 development board and upload the measured temperature and relative humidity values to the ThingSpeak cloud platform for data logging and visualization.

## Tools and Components Required

- ESP32 development board
- DHT11 temperature and humidity sensor
- Wi-Fi router or mobile hotspot
- Breadboard
- Jumper wires
- USB cable
- Computer with Arduino IDE
- ThingSpeak account and channel

## Theory

### ThingSpeak

ThingSpeak is an IoT analytics platform that allows users to collect, store, analyze, and visualize sensor data in real time. It provides channels with multiple fields to store sensor readings and generates graphical representations of the collected data.

### Application Programming Interface (API)

An API enables communication and data exchange between different software applications or devices. ThingSpeak provides API keys and HTTP-based interfaces that allow ESP32 to upload sensor readings and retrieve channel data. A channel's Write API Key is used to authorize data updates.

### Data Logging and Visualization

Data logging refers to the process of collecting and storing sensor readings over a period of time for monitoring and analysis. ThingSpeak provides graphical visualization tools that display uploaded temperature and humidity readings as time-based graphs, enabling users to observe variations in environmental conditions.

### GET Method in HTTP

The HTTP GET method is used to send a request to a server to access or retrieve resources. In ThingSpeak, the GET method can also be used to upload sensor readings by passing the channel's Write API Key and sensor values as query parameters in the URL. In this experiment, ESP32 uses an HTTP GET request to send temperature and humidity readings to the ThingSpeak cloud platform for storage and visualization.

**Example URL:**

```text
https://api.thingspeak.com/update?api_key=WRITE_API_KEY&field1=28.5&field2=65
```

Where:
- `api_key` – ThingSpeak channel Write API Key.
- `field1` – Temperature reading.
- `field2` – Relative humidity reading.

## Pin Connections

The DHT11 sensor is connected to the ESP32 as follows:

| DHT11 Sensor Pin | ESP32 Connection |
|---|---|
| VCC | 3V3 |
| OUT (Data) | GPIO 4 (D4) |
| GND | GND |

## Interfacing Diagram

The diagram shows the DHT11 sensor connected to the ESP32 development board. The sensor's data output is connected to GPIO 4.

![Interfacing diagram of ESP32 with DHT11](Interfacing%20Diagram.png)

*Figure 1: Circuit diagram of ESP32 interfaced with DHT11.*

## ESP32 Firmware Code

Before uploading the program, update the Wi-Fi SSID, Wi-Fi password, and ThingSpeak channel Write API Key. Do not publish actual Wi-Fi credentials or API keys in a public repository.

```cpp
#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

unsigned long previousUploadMillis = 0;
const unsigned long uploadInterval = 15000; // 15 seconds

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousUploadMillis >= uploadInterval) {
    previousUploadMillis = currentMillis;

    if (WiFi.status() == WL_CONNECTED) {
      float temperature = dht.readTemperature();
      float humidity = dht.readHumidity();

      if (isnan(temperature) || isnan(humidity)) {
        Serial.println("Failed to read from DHT11 sensor!");
        return;
      }

      Serial.printf("Temperature: %.2f °C,  Humidity: %.2f %% \n",
                    temperature, humidity);

      HTTPClient http;

      String url = "https://api.thingspeak.com/update?api_key=";
      url += apiKey;
      url += "&field1=";
      url += String(temperature);
      url += "&field2=";
      url += String(humidity);

      Serial.println("Sending data to ThingSpeak...");
      http.begin(url);

      int httpResponseCode = http.GET();

      if (httpResponseCode > 0) {
        Serial.print("HTTP Response Code: ");
        Serial.println(httpResponseCode);

        String response = http.getString();
        Serial.print("ThingSpeak Response: ");
        Serial.println(response);
      } else {
        Serial.print("Error sending GET request: ");
        Serial.println(httpResponseCode);
      }

      http.end();
    } else {
      Serial.println("WiFi disconnected!");
    }
  }
}
```

## ThingSpeak Channel Configuration

1. Sign in to your ThingSpeak account.
2. Create a new channel.
3. Enable **Field 1** and name it **Temperature**.
4. Enable **Field 2** and name it **Humidity**.
5. Save the channel.
6. Open the channel's **API Keys** tab and copy the **Write API Key**.
7. Enter the Write API Key in the `apiKey` variable in the ESP32 firmware.
8. Keep the channel fields mapped as follows:
   - Field 1: Temperature (°C)
   - Field 2: Relative humidity (%)

## Procedure

1. Connect the DHT11 sensor to the ESP32 according to the pin connection table.
2. Create and configure a ThingSpeak channel with Field 1 for temperature and Field 2 for humidity.
3. Enter the Wi-Fi SSID, password, and ThingSpeak Write API Key in the firmware.
4. Upload the program to the ESP32 using the Arduino IDE.
5. Open the Serial Monitor and set the baud rate to **115200**.
6. Wait for the ESP32 to connect to the Wi-Fi network.
7. Observe the temperature and humidity readings and the HTTP response information on the Serial Monitor.
8. Open the ThingSpeak channel and view the uploaded readings in the Field 1 and Field 2 graphs.

The firmware is configured to attempt an upload every **15 seconds**.

## Output

The ESP32 reads temperature and relative humidity values from the DHT11 sensor and uploads them to the ThingSpeak cloud platform using HTTP GET requests. The Serial Monitor displays the sensor readings, upload status, HTTP response code, and ThingSpeak response. The ThingSpeak channel displays the uploaded temperature and humidity readings as time-based graphs.

### Serial Monitor Output

![Serial Monitor output](Serial%20Monitor%20Output.jpg)

*Figure 2: Output on Serial Monitor.*

### ThingSpeak Output

![ThingSpeak channel output](ThingSpeak%20Window.jpg)

*Figure 3: Output on ThingSpeak platform.*

## Conclusion

The experiment demonstrated cloud integration using ESP32 and ThingSpeak by uploading DHT11 temperature and humidity readings through HTTP GET requests and visualizing the sensor data on the cloud platform in the form of graphs for remote monitoring.

## Library Required

Install the **DHT sensor library** (Adafruit) and its required dependency, **Adafruit Unified Sensor**, through the Arduino IDE Library Manager. The `WiFi` and `HTTPClient` libraries are provided by the ESP32 Arduino core.
