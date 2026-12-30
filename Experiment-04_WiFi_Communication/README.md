# Experiment 04: Establish Wi-Fi Connectivity Using ESP32 and Transmit Sensor Data to a Serial Monitor/Web Server

## Lab Outcome

**LO2:** Implement I2C and Wi-Fi communication interfaces using ESP32 for data acquisition and exchange.

## Aim

To establish Wi-Fi connectivity using the ESP32 microcontroller, interface a temperature sensor, and transmit the sensor data to the Arduino IDE Serial Monitor and a web server for remote monitoring.

## Tools and Components Required

- ESP32 development board
- DHT11 temperature sensor
- Wi-Fi router or mobile hotspot
- Breadboard
- Jumper wires
- USB cable
- Smartphone or computer with a web browser

## Theory

The ESP32 is a powerful microcontroller with built-in Wi-Fi and Bluetooth capabilities, making it suitable for Internet of Things (IoT) applications. Wi-Fi connectivity allows the ESP32 to communicate wirelessly with other devices over a local network or the internet. In this experiment, DHT11 temperature sensor is interfaced with the ESP32 to measure the surrounding temperature. The DHT11 is a digital temperature and humidity sensor used to measure the surrounding environmental temperature and relative humidity. The sensor contains an internal signal-processing circuit and an analog-to-digital conversion unit that converts the measured physical quantities into digital data. The DHT11 communicates with a microcontroller using a single-wire digital communication protocol, through which it transmits temperature and humidity readings.

The ESP32 then connects to a Wi-Fi network using the network SSID and password. Once connected, the measured temperature is transmitted to the Arduino IDE Serial Monitor and made available through a web server hosted by the ESP32. A user connected to the same Wi-Fi network can access the ESP32 web server through its IP address using a web browser and view the latest sensor reading. This experiment demonstrates wireless communication, sensor data acquisition, and basic IoT-based remote monitoring.

## Pin Connections

| DHT11 Sensor Pin | ESP32 Connection |
|---|---|
| VCC | 3V3 |
| OUT (Data) | GPIO 4 (D4) |
| GND | GND |

## Interfacing Diagram

![Interfacing diagram of ESP32 with DHT11](Interfacing%20Diagram.png)

*Figure 1: Interfacing diagram of ESP32 with DHT11.*

## ESP32 Firmware Code

Before uploading the program, replace `"Name of Wifi"` and `"Password of Wifi"` with the SSID and password of your Wi-Fi network or mobile hotspot.

```cpp
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

const char* ssid = "Name of Wifi";
const char* password = "Password of Wifi";

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);
float temperature = 0;
float humidity = 0;

void readSensor() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
    Serial.printf("Temperature: %.2f °C,   Humidity: %.2f % \n", t, h);
  }
}

void handleRoot() {
  readSensor();
  String webpage = "<!DOCTYPE html><html>";
  webpage += "<head>";
  webpage += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  webpage += "<meta http-equiv='refresh' content='5'>";
  webpage += "<title>ESP32 IoT Monitor</title>";
  webpage += "<style>";
  webpage += "body {font-family: Arial; text-align:center;";
  webpage += "background:#eef2f7; margin:30px;}";
  webpage += ".card {background:white; padding:25px;";
  webpage += "margin:15px auto; max-width:350px;";
  webpage += "border-radius:12px;}";
  webpage += "h1 {color:#164e8a;}";
  webpage += ".value {font-size:30px; color:#16834a;}";
  webpage += "</style>";
  webpage += "</head><body>";
  webpage += "<h1>ESP32 IoT Monitor</h1>";
  webpage += "<div class='card'>";
  webpage += "<h2>Temperature</h2>";
  webpage += "<p class='value'>";
  webpage += String(temperature, 1);
  webpage += " &deg;C</p>";
  webpage += "</div>";
  webpage += "<div class='card'>";
  webpage += "<h2>Humidity</h2>";
  webpage += "<p class='value'>";
  webpage += String(humidity, 1);
  webpage += " %</p>";
  webpage += "</div>";
  webpage += "<p>Page refreshes every 5 seconds</p>";
  webpage += "</body></html>";
  server.send(200, "text/html", webpage);
}

void connectWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Wi-Fi Connected!");
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Signal Strength: ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  connectWiFi();
  server.on("/", handleRoot);
  server.begin();
  Serial.println("Web Server Started!");
  Serial.print("Open browser at: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }
  else {
    Serial.println("Wi-Fi Disconnected!");
    WiFi.disconnect();
    connectWiFi();
  }
}
```

## Procedure to View Sensor Data

1. Connect the DHT11 sensor to the ESP32 according to the pin connection table.
2. Enter the Wi-Fi network SSID and password in the firmware code.
3. Upload the program to the ESP32 using the Arduino IDE.
4. Open the Serial Monitor and set the baud rate to **115200**.
5. After the ESP32 connects to Wi-Fi, note the IP address displayed on the Serial Monitor.
6. Connect a smartphone or computer to the same Wi-Fi network.
7. Open a web browser and enter the IP address displayed by the ESP32, for example, `http://192.168.x.x`.
8. View the temperature and humidity readings on the ESP32 IoT Monitor webpage. The webpage refreshes every five seconds.

## Output

The ESP32 establishes Wi-Fi connectivity and makes the DHT11 temperature and humidity readings available through its web server. The Serial Monitor displays the Wi-Fi connection status, SSID, IP address, signal strength and sensor readings. The web page displays the temperature and humidity values and refreshes every five seconds.

### Serial Monitor Output

![Serial Monitor output](Serial%20Monitor.jpg)

*Figure 2(a): Serial Monitor window.*

### Web Output

![Web server output](WebAccess.jpg)

*Figure 2(b): Web output window.*

## Conclusion

Wi-Fi connectivity was successfully established using the ESP32 microcontroller. The DHT11 temperature sensor was interfaced with the ESP32, and the measured temperature and humidity data was transmitted to the Arduino IDE Serial Monitor and displayed on a web server through a web browser. Thus, wireless sensor data monitoring was successfully implemented.
