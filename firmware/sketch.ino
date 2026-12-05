#include "sensors.h"
#include "detection.h"
#include "alerts.h"
#include "mqtt_client.h"

float distances[3] = {-1, -1, -1};
int badCount[3] = {0, 0, 0};  // lectures incohérentes consécutives par secteur
unsigned long last = 0, seq = 0;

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

    // Mesurer les distances (-1 = pas d'écho, -2 = lecture incohérente)
    for (int i = 0; i < 3; i++) {
      distances[i] = measure(i);
      badCount[i] = distances[i] == -2 ? badCount[i] + 1 : 0;
      delay(30);
    }

    // Identifier l'obstacle le plus proche
    int k = closest(distances);

    const char* names[] = {
      "gauche", "centre", "droite"
    };

    float x = k < 0 ? -1 : distances[k];

    // Capteurs en défaut : 3 lectures incohérentes de suite (ex. "g+d")
    const char letters[] = "gcd";
    char defaut[8];
    int n = 0;
    for (int i = 0; i < 3; i++) {
      if (badCount[i] >= 3) {
        if (n) defaut[n++] = '+';
        defaut[n++] = letters[i];
      }
    }
    if (n) defaut[n] = 0; else strcpy(defaut, "aucun");

    // Construire le message JSON (les champs g, c, d, alerte, niveau sont inchangés)
    char msg[256];

    snprintf(
      msg,
      sizeof(msg),
      "{\"g\":%.1f,\"c\":%.1f,\"d\":%.1f,"
      "\"alerte\":\"%s\",\"niveau\":\"%s\","
      "\"mode\":\"%s\",\"defaut\":\"%s\",\"seq\":%lu,\"t\":%lu}",
      distances[0] < 0 ? -1.0f : distances[0],
      distances[1] < 0 ? -1.0f : distances[1],
      distances[2] < 0 ? -1.0f : distances[2],
      k < 0 || x > cfg.range ? "aucune" : names[k],
      level(x),
      cfg.silent ? "silencieux" : "normal",
      defaut,
      seq++,
      millis()
    );

    Serial.println(msg);

    // Publier les données MQTT (sans réseau : les alertes locales continuent)
    if (mqtt.connected()) {
      mqtt.publish(TOPIC, msg);
    }
  }

  // Actualiser les alertes sonores
  updateAlerts(distances);

  delay(5);
}
