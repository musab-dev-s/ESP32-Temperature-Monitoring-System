#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#define SENSOR_PIN 4
#define DHTTYPE DHT22

#define GREEN_LED 23
#define YELLOW_LED 22
#define BUZZER_PIN 21

DHT dht(SENSOR_PIN, DHTTYPE);
void setup() {  
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");

  dht.begin();
}
void executeAction(float temperature) 
{
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  noTone(BUZZER_PIN);
  if (temperature > 40)
  { 
      // turn on the buzzer
      for(int i = 0; i < 5; i++);
      {
        tone(BUZZER_PIN,1000,200); //1khz 200ms
        delay(500); //500 miliseconds selay
      } 
      noTone(BUZZER_PIN);

  }  
  else if(temperature > 20)
  {
    // turn on yellow led
    digitalWrite(YELLOW_LED, HIGH);
  }
  else
  {
     // turn on green led
     digitalWrite(GREEN_LED, HIGH);
  }
}  
void loop() {
  float temperature = dht.readTemperature();
  executeAction(temperature);
  Serial.printf("Temperature: %2f\r\n",temperature);
  
  
  //delay(1000); // this speeds up the simulation
}
