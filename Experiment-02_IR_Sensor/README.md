# Experiment 02: Interface an IR Sensor with ESP32 and Implement LED Control as an Actuator

## Lab Outcome

**LO1:** Interface sensors and actuators with ESP32 to acquire environmental data and control external devices.

## Aim

To interface an Infrared (IR) sensor with the ESP32 microcontroller and control an LED as an actuator based on the detection of an object.

## Tools and Components Required

- ESP32 development board
- IR obstacle detection sensor module
- LED (Light Emitting Diode)
- 220 Ω or 330 Ω resistor
- Breadboard
- Jumper wires
- Micro USB cable

## Theory

An Infrared (IR) sensor is an electronic device used to detect the presence of objects by using infrared light. It generally consists of an IR transmitter (IR LED) and an IR receiver. The transmitter emits infrared radiation, which gets reflected when it strikes an object. The reflected infrared radiation is detected by the receiver, and the sensor module generates a digital output signal depending on the presence or absence of an object. The ESP32 microcontroller reads this digital output through one of its GPIO pins and processes the information. Based on the sensor output, the ESP32 controls an LED, which acts as an actuator. When an object is detected, the ESP32 switches ON the LED, and when the object is removed, the LED is switched OFF. This experiment demonstrates the use of sensors and actuators in an embedded system and introduces the basic concept of object detection and automatic control.

### Typical Specifications of IR Sensor Module

- **Operating Voltage:** 3.3 V–5 V DC
- **Current Consumption:** ~0.06 mA to 20 mA
- **Detection Range:** ~2 cm to 10 cm (adjustable via onboard potentiometer; effective range varies by surface color and reflectivity)

## Pin Connections

The connections shown in the experiment's interfacing diagram are listed below.

### IR Sensor Module to ESP32

| IR Sensor Pin | ESP32 Connection |
|---|---|
| VCC | 3V3 |
| GND | GND |
| OUT | GPIO 4 (D4) |

### External LED to ESP32

| LED Connection | ESP32 Connection |
|---|---|
| GPIO control | GPIO 21 (D21) through a 220 Ω resistor to the LED anode (+) |
| LED cathode (−) | GND |

**Note:** The firmware is configured for an external LED on GPIO 21. To use the ESP32 onboard LED instead, comment out `#define LED_PIN 21` and uncomment `#define LED_PIN 2` in the program.

## Interfacing Diagram

The following diagram shows the IR sensor module connected to GPIO 4 and the external LED connected to GPIO 21 through a 220 Ω resistor.

![Interfacing of IR sensor module with ESP32](Interfacing-Diagram.png)

*Figure 1: Interfacing diagram.*

## ESP32 Firmware Code

```cpp
#define IR_SENSOR 4
#define LED_PIN 21        //To Use off-board LED, comment this line
//#define LED_PIN 2      //To use On-board LED uncomment this line

int sensorState;

void setup()
{
  Serial.begin(115200);
  pinMode(IR_SENSOR, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.println("IR Sensor and LED Control");
}

void loop()
{
  sensorState = digitalRead(IR_SENSOR);

  if (sensorState == LOW)
  {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Object Detected - LED ON");
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
    Serial.println("No Object - LED OFF");
  }

  delay(500);
}
```

## Output

The ESP32 reads the digital output of the IR sensor. When the sensor output is **LOW**, the ESP32 identifies that an object has been detected, switches ON the LED, and prints `Object Detected - LED ON` on the Serial Monitor. When the sensor output is **HIGH**, the LED is switched OFF and the Serial Monitor displays `No Object - LED OFF`.

The Serial Monitor is configured at **115200 baud**.

### Serial Monitor Output

![Serial Monitor window](Serial-Monitor.jpeg)

*Figure 2: Serial Monitor window.*

### Hardware Output

![Output on hardware](Hardware-Output.jpeg)

*Figure 3: Output on hardware.*

## Conclusion

The IR sensor was successfully interfaced with the ESP32 microcontroller. The LED was controlled as an actuator based on the detection of an object. When an object was detected, the LED turned ON, and when the object was removed, the LED turned OFF.
