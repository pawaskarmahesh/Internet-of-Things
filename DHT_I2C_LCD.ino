#include "DHT.h"
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,20,4);  
#define DHTPIN 2 
#define DHTTYPE DHT11
float h, t;

DHT dht(DHTPIN, DHTTYPE);

void setup()
{ delay(2000);
  lcd.init();                      
  lcd.init();
  dht.begin();
  Serial.begin(9600);
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Temp =       ");
  lcd.print((char)223);
  lcd.print("C");
  lcd.setCursor(0,1);
  lcd.print("Humi =       %");
}

void loop()
{ t = dht.readTemperature();
  h = dht.readHumidity();
  
  if (isnan(h) || isnan(t)){
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  Serial.printf("Temperature: %.2f °C,   Humidity: %.2f % \n", t, h);
  
  lcd.setCursor(7,0);
  lcd.print(t, 2);

  lcd.setCursor(7,1);
  lcd.print(h, 2);
  delay(2000);
}
