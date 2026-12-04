#include "sensors.h"
#include "detection.h"
#include "alerts.h"
#include "mqtt_client.h"

float distances[3] = {-1, -1, -1};
unsigned long last = 0;

void setup() {
  Serial.begin(115200);

  initSensors();
  initAlerts();
  initNetwork();
}

void loop() {
  serviceNetwork();

  if (millis() - last >= 500) {
    last = millis();

    // Mesurer les distances
    for (int i = 0; i < 3; i++) {
      distances[i] = measure(i);
      delay(30);
    }

    // Identifier l'obstacle le plus proche
    int k = closest(distances);

    const char* names[] = {
      "gauche", "centre", "droite"
    };

    float x = k < 0 ? -1 : distances[k];

    // Construire le message JSON
    char msg[220];

    snprintf(
      msg,
      sizeof(msg),
      "{\"g\":%.1f,\"c\":%.1f,\"d\":%.1f,"
      "\"alerte\":\"%s\",\"niveau\":\"%s\"}",
      distances[0],
      distances[1],
      distances[2],
      k < 0 || x > 200 ? "aucune" : names[k],
      level(x)
    );

    Serial.println(msg);

    // Publier les données MQTT
    if (mqtt.connected()) {
      mqtt.publish(TOPIC, msg);
    }
  }

  // Actualiser les alertes sonores
  updateAlerts(distances);

  delay(5);
}