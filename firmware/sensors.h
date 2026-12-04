#pragma once
const int TRIG[]={13,26,32}, ECHO[]={14,27,33};
void initSensors(){for(int i=0;i<3;i++){pinMode(TRIG[i],OUTPUT);pinMode(ECHO[i],INPUT);}}
float measure(int i){digitalWrite(TRIG[i],LOW);delayMicroseconds(2);digitalWrite(TRIG[i],HIGH);delayMicroseconds(10);digitalWrite(TRIG[i],LOW);unsigned long t=pulseIn(ECHO[i],HIGH,26000);return t? t*0.0343/2:-1;}
