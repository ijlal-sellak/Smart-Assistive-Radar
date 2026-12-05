#pragma once

// Seuils de détection, modifiables à distance
// (commandes MQTT "set_thresholds" et "set_mode", voir mqtt_client.h)
struct Config {
  float danger  = 50;     // cm : en dessous -> "danger"
  float warning = 100;    // cm : en dessous -> "avertissement"
  float range   = 200;    // cm : portée utile, au-delà -> "libre"
  bool  silent  = false;  // true : buzzers coupés, les niveaux restent publiés
};
Config cfg;

// Seuils cohérents : 5 <= danger < warning < range <= 400 (portée du HC-SR04)
bool thresholdsValid(float d, float w, float r) {
  return d >= 5 && d < w && w < r && r <= 400;
}

const char* level(float d) {
  if (d < 0) return "inconnu";
  if (d < cfg.danger) return "danger";
  if (d < cfg.warning) return "avertissement";
  if (d <= cfg.range) return "attention";
  return "libre";
}

// Indice du secteur le plus proche (lectures valides uniquement), -1 si aucune
int closest(float *d) {
  int k = -1;
  for (int i = 0; i < 3; i++)
    if (d[i] >= 0 && (k < 0 || d[i] < d[k])) k = i;
  return k;
}
