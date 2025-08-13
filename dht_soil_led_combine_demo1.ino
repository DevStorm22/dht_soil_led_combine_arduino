#include "dht.h"
#define dht_apin A0 // Analog Pin sensor is connected to Arduino
const int sensor_pin = A1;	/* Soil moisture sensor O/P pin */
int LED_red = 3;
int LED_green = 4;
int delayT = 1000; 

dht DHT;

void setup()
{
  Serial.begin(9600);
  delay(500);//Delay to let system boot
  Serial.println("DHT11 Humidity & temperature Sensor\n\n");
  delay(1000);//Wait before accessing Sensor
  pinMode(LED_red, OUTPUT); 
  pinMode(LED_green, OUTPUT);  
}

void loop()
{
	float moisture_percentage;
	int sensor_analog;
  DHT.read11(dht_apin);
	sensor_analog = analogRead(sensor_pin);
	moisture_percentage = ( 100 - ( (sensor_analog/1023.00) * 100 ) );
  Serial.print("Current humidity = ");
  Serial.print(DHT.humidity);
  Serial.print("%  ");
  Serial.print("temperature = ");
  Serial.print(DHT.temperature); 
  Serial.println("C  ");
	Serial.print("Moisture Percentage = ");
	Serial.print(moisture_percentage);
	Serial.print("%\n\n");
  delay(1000);//Wait 5 seconds before accessing sensor again. 
	if(moisture_percentage >= 0 && moisture_percentage <= 10)
	{	
    digitalWrite(LED_red, HIGH); 
		delay(delayT); 
		digitalWrite(LED_red, LOW); 
		delay(delayT);}
	else
	{
		digitalWrite(LED_green, HIGH); 
		delay(delayT); 
		digitalWrite(LED_green, LOW); 
		delay(delayT);
	}
}