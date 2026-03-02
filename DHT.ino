#include"DHT.h"
const int DataPin = 8;
#define BUZZERPIN 9
void setup()
{
    Serial.begin(9600);
    pinMode(DataPin, INPUT_PULLUP);
    pinMode( BUZZERPIN , OUTPUT);

}
void loop()
{
    float t, h;
    signals(DataPin);
    Data(&t,&h);
    Serial.print("Temp: ");
    Serial.println(t);
    Serial.print("Humidity: ");
    Serial.println(h);
    if(t>=25)
    {
        digitalWrite(BUZZERPIN,HIGH);
    }
    delay(2000);

}
