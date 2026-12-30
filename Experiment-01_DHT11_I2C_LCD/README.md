# Experiment 01: Interface DHT11 Temperature and Humidity Sensor with ESP32 and Display Sensor Readings on a 16×2 LCD

## Lab Outcome

**LO1:** Interface sensors and actuators with ESP32 to acquire environmental data and control external devices.

## Aim

To interface the DHT11 temperature and humidity sensor with the ESP32 development board and display the measured temperature and relative humidity values on a 16×2 LCD.

## Tools and Components Required

- ESP32 development board
- DHT11 temperature and humidity sensor
- 16×2 LCD display with I²C module
- Breadboard
- Jumper wires
- USB cable
- Computer System / laptop

## Theory

The DHT11 is a digital temperature and humidity sensor used to measure the surrounding environmental temperature and relative humidity. It consists of an NTC thermistor for temperature measurement and a capacitive sensing element for humidity measurement. The sensor contains an internal signal-processing circuit and an analog-to-digital conversion unit that converts the measured physical quantities into digital data. The DHT11 communicates with a microcontroller using a single-wire digital communication protocol, through which it transmits temperature and humidity readings. It operates with a supply voltage of approximately 3.3 V to 5 V and generally measures temperatures in the range of 0°C to 50°C and relative humidity in the range of 20% to 90%.

The ESP32 is a powerful microcontroller development board with built-in Wi-Fi and Bluetooth capabilities. It can interface with various digital and analog sensors and display devices. In this experiment, the DHT11 sensor is connected to one of the GPIO pins of the ESP32, which receives the digital temperature and humidity data from the sensor. The ESP32 processes the received information using the DHT sensor library. A 16×2 LCD with an I²C interface is connected to the ESP32 to display the measured values. The I²C interface uses two communication lines, namely SDA (Serial Data Line) and SCL (Serial Clock Line), reducing the number of GPIO pins required for LCD interfacing. The ESP32 reads the sensor values periodically and displays the temperature in degrees Celsius and relative humidity in percentage on the LCD. This experiment demonstrates the interfacing of digital sensors, I²C communication, and real-time environmental monitoring using ESP32.

## Pin Connections

The following connections are used in the interfacing diagram provided in the experiment write-up.

### DHT11 Sensor to ESP32

| DHT11 Pin | ESP32 Connection |
|---|---|
| VCC | 3V3 |
| OUT (Data) | GPIO 4 (D4) |
| GND | GND |

### 16×2 I²C LCD to ESP32

| LCD Pin | ESP32 Connection |
|---|---|
| VCC | VIN |
| GND | GND |
| SDA | GPIO 21 (D21) |
| SCL | GPIO 22 (D22) |

**I²C address used in the program:** `0x27`

## Interfacing Diagram

The diagram below shows the connections of the DHT11 sensor and 16×2 I²C LCD with the ESP32 development board.

![Interfacing of DHT11 and 16×2 LCD with ESP32](<Interfacing diagram.jpg>)

*Figure 1: Interfacing of DHT11 and LCD 16×2 with ESP32.*

## Firmware Code

```cpp
#include "DHT.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define DHTPIN 4
#define DHTTYPE DHT11

float h, t;

DHT dht(DHTPIN, DHTTYPE);

void setup()
{
  delay(2000);
  lcd.init();
  lcd.init();
  dht.begin();
  Serial.begin(9600);
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Temp =         ");
  lcd.print((char)223);
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Humi =         %");
}

void loop()
{
  t = dht.readTemperature();
  h = dht.readHumidity();

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  Serial.printf("Temperature: %.2f °C,     Humidity: %.2f %% \n", t, h);

  lcd.setCursor(7, 0);
  lcd.print(t, 2);

  lcd.setCursor(7, 1);
  lcd.print(h, 2);

  delay(2000);
}
```

## Output

The ESP32 reads the temperature and relative humidity values from the DHT11 sensor. The readings are displayed in the Arduino IDE Serial Monitor and on the 16×2 LCD.

- **Serial Monitor:** Displays the temperature in degrees Celsius and relative humidity in percentage.
- **16×2 LCD:** Displays the temperature on the first row and relative humidity on the second row.

![Serial Monitor Output](<Serial Monitor.jpg>)

*Figure 2(a): Output on Serial Monitor.*

![Serial Monitor Output](<Actual Output.jpeg>)

*Figure 2(b): Output on hardware.*

## Conclusion

The DHT11 temperature and humidity sensor was successfully interfaced with the ESP32 development board. The ESP32 read the environmental temperature and relative humidity values and displayed the measured readings on a 16×2 LCD.
