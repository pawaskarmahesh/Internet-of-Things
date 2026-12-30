# Experiment 06: Implementation of HTTP/REST Communication Protocol Using ESP32 for Data Transmission Between IoT Device and Server

## Lab Outcome

**LO3:** Implement MQTT and HTTP/REST communication protocols using ESP32 for data transmission and exchange between IoT devices and servers.

## Aim

To interface a DHT11 sensor with ESP32 and implement HTTP/REST communication to transmit sensor data to a Node.js server and display the received data through a web browser.

## Tools and Components Required

- ESP32 development board
- DHT11 temperature and humidity sensor
- Wi-Fi router or mobile hotspot
- Breadboard
- Jumper wires
- USB cable
- Computer with a web browser
- Visual Studio Code (VS Code)
- Node.js and npm
- Express.js

## Theory

### HTTP (Hypertext Transfer Protocol)

HTTP is an application-layer communication protocol used for data exchange between clients and servers over a network. It follows a request-response model and provides methods such as GET and POST, which are used in this experiment to retrieve and transmit sensor data.

### REST API

REST API is an architectural approach used to enable communication between different applications and devices through standard HTTP methods. In this experiment, REST API endpoints are developed to receive temperature and humidity readings from ESP32 using HTTP POST and provide the latest sensor data using HTTP GET.

### JSON

JSON is a lightweight, text-based data-interchange format that represents information using key-value pairs. In this experiment, ESP32 converts the temperature and humidity readings into JSON format before transmitting them to the Node.js server.

### Node.js

Node.js is an open-source, cross-platform JavaScript runtime environment that allows JavaScript code to execute outside a web browser. In this experiment, Node.js provides the runtime environment for executing the server application that receives and processes sensor data transmitted by ESP32.

### Express.js

Express.js is a lightweight web application framework built on Node.js that simplifies the development of web servers and REST APIs.

## System Architecture

The ESP32 reads temperature and humidity values from the DHT11 sensor and sends the readings in JSON format to the Node.js server using an HTTP POST request over Wi-Fi. The server receives and stores the latest readings. A web browser retrieves the stored sensor data from the server using an HTTP GET request.

![System architecture](Architecture.jpg)

*Figure 1: System architecture.*

## Pin Connections

The DHT11 sensor is connected to the ESP32 as follows:

| DHT11 Sensor Pin | ESP32 Connection |
|---|---|
| VCC | 3V3 |
| OUT (Data) | GPIO 4 (D4) |
| GND | GND |

## Interfacing Diagram

![Interfacing of ESP32 with DHT11](Interfacing%20Diagram.png)

*Figure 2: Interfacing of ESP32 with DHT11.*

## ESP32 Firmware Code

Before uploading the program, update the Wi-Fi SSID and password. Also replace the server IP address with the current local IP address of the computer running the Node.js server. The ESP32 and computer must be connected to the same Wi-Fi network.

```cpp
#include "DHT.h"
#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
float h, t;

// Enter your Wi-Fi credentials locally. Do not publish real credentials.
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Replace with the computer's current local IP address.
const char* serverURL = "http://YOUR_SERVER_IP:3000/sensor-data";

void setup()
{
  delay(2000);
  Serial.begin(115200);
  dht.begin();

  Serial.println("Connecting to Wi-Fi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi Connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop()
{
  t = dht.readTemperature();
  h = dht.readHumidity();

  if (isnan(h) || isnan(t))
  {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  Serial.printf("Temperature: %.2f C, Humidity: %.2f %%\n", t, h);

  if (WiFi.status() == WL_CONNECTED)
  {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{\"temperature\":";
    jsonData += String(t, 2);
    jsonData += ",\"humidity\":";
    jsonData += String(h, 2);
    jsonData += "}";

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode > 0)
    {
      Serial.print("HTTP Response Code: ");
      Serial.println(httpResponseCode);
      Serial.println("Server Response:");
      Serial.println(http.getString());
    }
    else
    {
      Serial.print("Error sending data: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  }
  else
  {
    Serial.println("Wi-Fi disconnected!");
  }

  delay(2000);
}
```

## Node.js Server Code (`server.js`)

Create a project folder in VS Code and save the following code in a file named `server.js`.

```js
const express = require('express');

const app = express();
const PORT = 3000;

app.use(express.json());

let sensorData = {
    temperature: 0,
    humidity: 0
};

app.post('/sensor-data', (req, res) => {
    sensorData = req.body;

    console.log('Data received from ESP32:');
    console.log(sensorData);

    res.json({
        message: 'Sensor data received successfully',
        data: sensorData
    });
});

app.get('/sensor-data', (req, res) => {
    res.json(sensorData);
});

app.listen(PORT, '0.0.0.0', () => {
    console.log(`Server running on port ${PORT}`);
});
```

## Running the Node.js Server

1. Install Node.js on the computer, if it is not already installed.
2. Open the project folder in VS Code.
3. Open the VS Code terminal.
4. Initialize the Node.js project and install Express.js by running:

   ```bash
   npm init -y
   npm install express
   ```

5. Save the server program as `server.js`.
6. Start the server using:

   ```bash
   node server.js
   ```

7. The terminal should display:

   ```text
   Server running on port 3000
   ```

## Procedure

1. Connect the DHT11 sensor to the ESP32 according to the pin connection table.
2. Enter the Wi-Fi SSID and password in the ESP32 firmware.
3. Enter the computer's current local IP address in the `serverURL` variable, using the format `http://YOUR_SERVER_IP:3000/sensor-data`.
4. Start the Node.js server in VS Code.
5. Upload the ESP32 firmware using Arduino IDE.
6. Open the Arduino IDE Serial Monitor and set the baud rate to **115200**.
7. Observe the temperature and humidity readings, HTTP response code and server response on the Serial Monitor.
8. To view the latest sensor readings in a browser, enter the following URL, replacing `YOUR_SERVER_IP` with the computer's current local IP address:

   ```text
   http://YOUR_SERVER_IP:3000/sensor-data
   ```

## Output

The ESP32 reads temperature and humidity values from the DHT11 sensor and transmits them to the Node.js server using HTTP POST requests in JSON format. The server displays the received readings in the VS Code terminal and returns a response to the ESP32. The web browser retrieves the latest sensor readings using an HTTP GET request.

### Serial Monitor Output

![ESP32 Serial Monitor output](Serial%20Monitor.jpg)

*Figure 3(a): Serial Monitor output.*

### VS Code Terminal Output

![VS Code terminal output](VS%20Code%20output.jpg)

*Figure 3(b): VS Code terminal showing the received sensor data.*

### Browser Output

![Browser output](Browser%20output.jpg)

*Figure 3(c): Browser displaying the latest sensor readings received from the server.*

## Conclusion

The experiment was successfully implemented by interfacing the DHT11 sensor with the ESP32 and establishing HTTP/REST communication with a Node.js server. The ESP32 transmitted sensor readings to the server using HTTP POST requests in JSON format, while the web browser retrieved the latest readings using HTTP GET requests.

## Important Notes

- The server stores the latest sensor reading in a variable in RAM. The data is not permanently stored in a database and is reset when the Node.js server restarts.
- The computer's local IP address may change when it reconnects to the network. Update `serverURL` in the ESP32 firmware if the IP address changes.
- Keep actual Wi-Fi credentials out of public repositories. Use your own credentials locally when testing the firmware.
