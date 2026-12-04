# Architecture
HC-SR04 x3 → ESP32 → MQTT TCP → HiveMQ → MQTT WebSocket sécurisé → Dashboard.
ESP32 → deux buzzers; dashboard → Web Audio HRTF.
Contrat JSON : {"g":120,"c":45,"d":300,"alerte":"centre","niveau":"danger"}. Distances en cm, -1 = mesure inconnue. Publication cible 500 ms. Le dashboard recalcule les alertes à partir des distances.
Jour 1 : développement parallèle. Jour 2 : intégration, recette et présentation.
