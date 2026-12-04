#pragma once
#include <WiFi.h>
#include <PubSubClient.h>
WiFiClient net; PubSubClient mqtt(net);
const char* TOPIC="assistive-radar/demo-change-me/telemetry";
void initNetwork(){WiFi.begin("Wokwi-GUEST","",6);mqtt.setServer("broker.hivemq.com",1883);mqtt.setSocketTimeout(2);}
void serviceNetwork(){static unsigned long last=0;if(WiFi.status()!=WL_CONNECTED)return;if(!mqtt.connected()&&millis()-last>=5000){last=millis();String id="radar-"+String((uint32_t)ESP.getEfuseMac(),HEX)+String(random(65535),HEX);mqtt.connect(id.c_str());}if(mqtt.connected())mqtt.loop();}
