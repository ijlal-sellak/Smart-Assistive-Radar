#pragma once

// Secteurs : 0 = gauche, 1 = centre, 2 = droite
const int TRIG[] = {13, 26, 32}, ECHO[] = {14, 27, 33};
const float MIN_CM = 2, MAX_CM = 400;  // plage utile du HC-SR04

// Injection de test (commande "inject") : force la lecture d'un secteur
float forcedVal[3] = {0, 0, 0};
unsigned long forcedUntil[3] = {0, 0, 0};
bool forcedOn[3] = {false, false, false};

void initSensors() {
  for (int i = 0; i < 3; i++) {
    pinMode(TRIG[i], OUTPUT);
    pinMode(ECHO[i], INPUT);
  }
}

// Distance brute en cm, -1 si aucun écho
float rawMeasure(int i) {
  digitalWrite(TRIG[i], LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG[i], HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG[i], LOW);
  unsigned long t = pulseIn(ECHO[i], HIGH, 26000);
  return t ? t * 0.0343 / 2 : -1;
}

// Contrôle de cohérence d'une lecture. Retourne :
//   distance en cm  : lecture valide (2 à 400 cm)
//   -1              : aucun écho ou hors portée (> 400 cm)
//   -2              : lecture incohérente (valeur négative, NaN ou < 2 cm)
float checkReading(float d) {
  if (isnan(d) || (d < 0 && d != -1)) return -2;
  if (d == -1) return -1;
  if (d < MIN_CM) return -2;
  if (d > MAX_CM) return -1;
  return d;
}

float measure(int i) {
  if (forcedOn[i]) {
    if ((long)(forcedUntil[i] - millis()) > 0) return checkReading(forcedVal[i]);
    forcedOn[i] = false;
  }
  return checkReading(rawMeasure(i));
}
