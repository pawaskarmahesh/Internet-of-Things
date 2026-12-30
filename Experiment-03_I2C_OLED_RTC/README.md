# Experiment 03: Implement I²C Communication Between ESP32 and Peripheral Devices Using OLED and RTC

## Lab Outcome

**LO2:** Implement I2C and Wi-Fi communication interfaces using ESP32 for data acquisition and exchange.

## Aim

To implement I²C communication between the ESP32 microcontroller and peripheral devices such as an OLED display and a DS3231 Real-Time Clock (RTC) module, and display real-time clock information on the OLED display.

## Tools and Components Required

- ESP32 development board
- 1.3-inch OLED display (128 × 64 pixels, I²C interface)
- DS3231 Real-Time Clock (RTC) module
- Breadboard
- Jumper wires
- USB cable
- Computer with Arduino IDE

## Theory

I²C (Inter-Integrated Circuit) is a synchronous serial communication protocol used to establish communication between a microcontroller and multiple peripheral devices. It uses two communication lines: Serial Data (SDA) and Serial Clock (SCL). The SDA line is used to transfer data, while the SCL line provides the clock signal for synchronization. I²C communication follows a master-slave architecture in which the master device controls the communication process and communicates with slave devices using their unique addresses.

The ESP32 acts as the master, while the OLED display and DS3231 RTC module act as slave devices. In this experiment, the OLED display is used to display information, whereas the DS3231 RTC module maintains accurate date and time information using its internal clock and backup battery. Both devices are connected to the same SDA and SCL lines of the ESP32. The ESP32 communicates with the RTC to retrieve the current date and time and sends the received information to the OLED display. This experiment demonstrates the implementation of I²C communication with multiple peripheral devices using a common communication bus.

### Commonly Used OLED Display Controllers

| Controller | Typical use / feature |
|---|---|
| SSD1306 | Used in 0.96-inch displays; resolution: 128 × 64 pixels |
| SH1106 | Used in 1.3-inch displays; resolution: 132 × 64 pixels |
| SSD1327 | Used in grayscale displays; resolution: 128 × 128 pixels |
| SSD1331 | Supports 16-bit colour; resolution: 96 × 64 pixels |

## Pin Connections

The OLED display and DS3231 RTC module are connected in parallel to the ESP32 I²C bus. Both devices share the same SDA and SCL connections.

| ESP32 Pin | OLED Display | DS3231 RTC Module |
|---|---|---|
| 3.3V | VCC | VCC |
| GND | GND | GND |
| GPIO 21 (SDA) | SDA | SDA |
| GPIO 22 (SCL) | SCL | SCL |

### I²C Device Addresses Used

| Device | I²C address |
|---|---|
| OLED display | `0x3C` |
| DS3231 RTC module | `0x68` |

## Interfacing Diagram

The following diagram illustrates the ESP32 connected to the OLED display and DS3231 RTC module through the common I²C bus.

![Interfacing diagram of ESP32 with OLED and RTC](Interface%20Diagram.png)

*Figure 1: Interfacing of ESP32 with OLED and RTC.*

## ESP32 Firmware Code

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// SH1106 OLED initialization
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int ss = 0;
int mi = 0;
int hr = 0;

void setup()
{
  Wire.begin(21, 22);
  Serial.begin(9600);

  if (!display.begin(0x3C, true))
  {
    Serial.println("OLED initialization failed!");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  ss = bin2bcd(40);
  mi = bin2bcd(59);
  hr = bin2bcd(12);

  Wire.beginTransmission(0x68);
  Wire.write((byte)0);
  Wire.write(ss);
  Wire.write(mi);
  Wire.write(hr);
  Wire.endTransmission();

  display.setTextSize(1);
  display.setCursor(20, 25);
  display.println("RTC Initialized");
  display.display();
  delay(1500);
}

void loop()
{
  // Read time from DS3231
  Wire.beginTransmission(0x68);
  Wire.write((byte)0);
  Wire.endTransmission();

  Wire.requestFrom(0x68, 3);

  if (Wire.available() >= 3)
  {
    ss = bcd2bin(Wire.read());
    mi = bcd2bin(Wire.read());
    hr = bcd2bin(Wire.read());
  }

  // Display time on Serial Monitor
  Serial.println("HH : MM : SS");
  Serial.print(hr);
  Serial.print(" : ");
  Serial.print(mi);
  Serial.print(" : ");
  Serial.println(ss);

  // Display time on OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(25, 5);
  display.println("REAL TIME CLOCK");
  display.drawLine(0, 18, 127, 18, SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 32);

  if (hr < 10) display.print("0");
  display.print(hr);
  display.print(":");

  if (mi < 10) display.print("0");
  display.print(mi);
  display.print(":");

  if (ss < 10) display.print("0");
  display.print(ss);

  display.display();
  delay(950);
}

// BCD to Binary conversion
byte bcd2bin(byte x)
{
  return ((((x >> 4) & 0xF) * 10) + (x & 0xF));
}

// Binary to BCD conversion
byte bin2bcd(int x)
{
  int a, b, result;
  a = x / 10;
  b = x % 10;
  a = (a << 4);
  result = a + b;
  return result;
}
```

## Output

The ESP32 reads the time information (hours, minutes and seconds) from the DS3231 RTC module through I²C communication. The retrieved time is displayed on the Serial Monitor and the OLED display.

- **Serial Monitor:** Displays the time in `HH : MM : SS` format.
- **OLED display:** Displays the heading `REAL TIME CLOCK` and the current time in hours, minutes and seconds.

### Serial Monitor Output

![Serial Monitor output](Serial%20Monitor.jpg)

*Figure 2: Output on Serial Monitor.*

### Actual Hardware Output

![Actual hardware output](Actual%20Output.jpeg)

*Figure 3: Output on hardware.*

## Conclusion

I²C communication was successfully implemented between the ESP32 microcontroller and the OLED display and DS3231 RTC module. The ESP32 successfully retrieved real-time date and time information from the RTC and displayed it on the OLED using the common I²C communication bus.

## Libraries Required

Install the following libraries in the Arduino IDE Library Manager:

- Adafruit GFX Library
- Adafruit SH110X

The `Wire` library is included with the ESP32 Arduino core.
