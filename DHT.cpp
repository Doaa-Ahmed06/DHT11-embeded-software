/*8bit integral RH data + 8bit decimal RH data + 8bit integral T data + 8bit decimal T
data + 8bit check sum. If the data transmission is right, the check-sum should be the last 8bit of
"8bit integral RH data + 8bit decimal RH data + 8bit integral T data + 8bit decimal T data".*/
#include <Arduino.h>
char DataReceived[40] = {};
void signals(int DataPin)
{
    // first signal from mcu to dht
    pinMode(DataPin, OUTPUT);
    digitalWrite(DataPin, LOW);
    delay(20);

    digitalWrite(DataPin, HIGH);
    delayMicroseconds(30);
    // waiting for a signal from dht
    pinMode(DataPin, INPUT);
    // high -> low
    while(digitalRead(DataPin) == HIGH);
    // low -> high
    while(digitalRead(DataPin) == LOW);
    // high => low start sending signals
    while(digitalRead(DataPin) == HIGH);
    for(int i=0; i<40; i++)
    {
        while(digitalRead(DataPin) == LOW);
        delayMicroseconds(40);
        if(digitalRead(DataPin) == LOW){
            DataReceived[i] = 0;}
        else{
            DataReceived[i] = 1;
        }
        while(digitalRead(DataPin) == HIGH);// مش فاهمه ليه لازم احطها
    }
}
void Data(float*temp, float*rh)
{
    int temp_in = 0,temp_dec = 0,rh_in = 0,rh_dec = 0,Check_sum = 0;
    for(int n=0; n<8; n++) rh_in = (rh_in << 1) | DataReceived[n];
    for(int n=8; n<16; n++) rh_dec = (rh_dec << 1) | DataReceived[n];
    for(int n=16; n<24; n++) temp_in = (temp_in << 1) | DataReceived[n];
    for(int n=24; n<32; n++) temp_dec = (temp_dec << 1) | DataReceived[n];
    for(int n=32; n<40; n++) Check_sum = (Check_sum << 1) | DataReceived[n];
    // make sure the data is correct
    if(Check_sum == (rh_in + rh_dec + temp_in + temp_dec))
    {
        *temp = temp_in + (temp_dec/100.0);
        *rh = rh_in + (rh_dec/100.0);
    }
    else{
        return 1;
    }
}
