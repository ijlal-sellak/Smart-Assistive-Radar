#pragma once
const int BUZZ[]={18,19};
void initAlerts(){for(int p:BUZZ)pinMode(p,OUTPUT);}
void updateAlerts(float *d){for(int i=0;i<2;i++){float x=d[i?2:0];if(d[1]>=0&&(x<0||d[1]<x))x=d[1];int period=x<50?120:x<100?300:700; if(x>=0&&x<=200&&millis()%period<80)tone(BUZZ[i],i?1300:850);else noTone(BUZZ[i]);}}
