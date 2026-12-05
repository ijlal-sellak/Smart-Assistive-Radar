#pragma once
#include "detection.h"

// Deux buzzers : gauche (850 Hz) et droite (1300 Hz). Le centre déclenche les deux.
const int BUZZ[] = {18, 19};

void initAlerts() {
  for (int p : BUZZ) pinMode(p, OUTPUT);
}

// Alertes locales : elles fonctionnent même sans réseau.
// Cadence selon les seuils configurés ; mode silencieux = buzzers coupés.
void updateAlerts(float *d) {
  if (cfg.silent) {
    for (int p : BUZZ) noTone(p);
    return;
  }
  for (int i = 0; i < 2; i++) {
    float x = d[i ? 2 : 0];
    if (d[1] >= 0 && (x < 0 || d[1] < x)) x = d[1];
    int period = x < cfg.danger ? 120 : x < cfg.warning ? 300 : 700;
    if (x >= 0 && x <= cfg.range && millis() % period < 80)
      tone(BUZZ[i], i ? 1300 : 850);
    else
      noTone(BUZZ[i]);
  }
}
