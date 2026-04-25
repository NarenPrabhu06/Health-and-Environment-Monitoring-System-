#include <OneWire.h>
#include <DallasTemperature.h>
#include <LiquidCrystal.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11

#define ONE_WIRE_BUS 3
#define GAS_SENSOR A0
#define HEART_SENSOR A1
#define BUZZER 4

LiquidCrystal lcd(7,8,9,10,11,12);

DHT dht(DHTPIN, DHTTYPE);

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void setup()
{
Serial.begin(9600);

lcd.begin(16,2);

dht.begin();
sensors.begin();

pinMode(BUZZER, OUTPUT);

lcd.setCursor(0,0);
lcd.print("Healthcare");
lcd.setCursor(0,1);
lcd.print("Monitoring");
delay(3000);
lcd.clear();
}

void loop()
{

sensors.requestTemperatures();
float bodyTemp = sensors.getTempCByIndex(0);

float humidity = dht.readHumidity();
float temp = dht.readTemperature();

int gasValue = analogRead(GAS_SENSOR);

int heartValue = analogRead(HEART_SENSOR);

lcd.setCursor(0,0);
lcd.print("T:");
lcd.print(bodyTemp);
lcd.print("C ");

lcd.print("H:");
lcd.print(humidity);

lcd.setCursor(0,1);
lcd.print("G:");
lcd.print(gasValue);

lcd.print(" HR:");
lcd.print(heartValue);

if(gasValue > 400)
{
digitalWrite(BUZZER, HIGH);
}
else
{
digitalWrite(BUZZER, LOW);
}

delay(2000);

lcd.clear();

}
