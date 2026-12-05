#pragma once
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "sensors.h"
#include "detection.h"

// ===== Identifiant de l'appareil =====
// DOIT être unique pour votre groupe (broker public partagé) et identique dans le dashboard.
#define DEVICE_ID "demo-change-me"
#define BASE_TOPIC "assistive-radar/" DEVICE_ID

const char* TOPIC        = BASE_TOPIC "/telemetry";  // appareil -> dashboard (toutes les 500 ms)
const char* TOPIC_STATUS = BASE_TOPIC "/status";     // {"etat":"online|offline"} retenu + testament MQTT
const char* TOPIC_CMD    = BASE_TOPIC "/cmd";        // dashboard -> appareil (ne jamais publier en retained)
const char* TOPIC_ACK    = BASE_TOPIC "/ack";        // appareil -> dashboard : résultat de chaque commande
const char* TOPIC_CFG    = BASE_TOPIC "/config";     // seuils et mode courants (retenu) : restaurés après redémarrage

WiFiClient net;
PubSubClient mqtt(net);
typedef StaticJsonDocument<512> Doc;

static unsigned long subscribedAt = 0, connectedAt = 0, netBlockedUntil = 0;
static bool cfgReceived = false;

// Publie les seuils et le mode courants (message retenu par le broker)
void publishConfig() {
  char b[128];
  snprintf(b, sizeof(b),
           "{\"danger\":%.1f,\"warning\":%.1f,\"range\":%.1f,\"mode\":\"%s\"}",
           cfg.danger, cfg.warning, cfg.range, cfg.silent ? "silencieux" : "normal");
  mqtt.publish(TOPIC_CFG, b, true);
}

// Réponse à une commande : {"ok":true,"cmd":"..."} ou {"ok":false,"cmd":"...","err":"..."}
void ack(bool ok, const char* cmd, const char* err = nullptr) {
  StaticJsonDocument<192> a;
  a["ok"] = ok;
  a["cmd"] = cmd;
  if (err) a["err"] = err;
  char b[200];
  serializeJson(a, b, sizeof(b));
  mqtt.publish(TOPIC_ACK, b);
  Serial.print("[CMD] ");
  Serial.println(b);
}

// Lit un nombre : 0 = champ absent, 1 = ok, -1 = présent mais pas un nombre
int getNum(Doc& d, const char* k, float& out) {
  if (!d.containsKey(k)) return 0;
  if (!d[k].is<float>()) return -1;
  out = d[k].as<float>();
  return 1;
}

// Valide puis applique "danger", "warning", "range" et "mode".
// kind : 0 = config retenue, 1 = set_thresholds (au moins un seuil), 2 = set_mode (mode obligatoire)
// Rien n'est modifié si une seule valeur est invalide.
bool applyParams(Doc& d, const char** err, int kind) {
  Config t = cfg;
  const char* keys[3] = {"danger", "warning", "range"};
  float* dst[3] = {&t.danger, &t.warning, &t.range};
  float v = 0;
  int nbNum = 0;
  for (int i = 0; i < 3; i++) {
    int r = getNum(d, keys[i], v);
    if (r < 0) { *err = "type_invalide"; return false; }
    if (r > 0) { *dst[i] = v; nbNum++; }
  }
  bool hasMode = d.containsKey("mode");
  if (hasMode) {
    if (!d["mode"].is<const char*>()) { *err = "type_invalide"; return false; }
    const char* m = d["mode"];
    if (!strcmp(m, "normal")) t.silent = false;
    else if (!strcmp(m, "silencieux")) t.silent = true;
    else { *err = "mode_inconnu"; return false; }
  }
  if ((kind == 1 && nbNum == 0) || (kind == 2 && !hasMode)) { *err = "champ_manquant"; return false; }
  if (!thresholdsValid(t.danger, t.warning, t.range)) { *err = "seuils_incoherents"; return false; }
  cfg = t;
  return true;
}

// Réception MQTT : commandes (cmd) et configuration retenue (config)
void onMessage(char* topic, byte* payload, unsigned int len) {
  bool fromCfg = strcmp(topic, TOPIC_CFG) == 0;

  // Une commande reçue juste après l'abonnement est un message retenu périmé : ignorée
  if (!fromCfg && millis() - subscribedAt < 1500) return;

  if (len > 300) { if (!fromCfg) ack(false, "?", "message_trop_long"); return; }

  // Lecture sur une copie (const char*) : le tampon MQTT n'est pas modifié
  Doc d;
  DeserializationError e = deserializeJson(d, (const char*)payload, len);
  if (e == DeserializationError::NoMemory) { if (!fromCfg) ack(false, "?", "message_trop_long"); return; }
  if (e || !d.is<JsonObject>()) { if (!fromCfg) ack(false, "?", "json_invalide"); return; }

  const char* err = nullptr;

  if (fromCfg) {
    if (applyParams(d, &err, 0)) { cfgReceived = true; Serial.println("[CFG] configuration restauree"); }
    else Serial.println("[CFG] configuration retenue invalide, ignoree");
    return;
  }

  if (!d["cmd"].is<const char*>()) { ack(false, "?", "champ_manquant"); return; }
  char cn[25];
  strncpy(cn, d["cmd"].as<const char*>(), sizeof(cn) - 1);
  cn[sizeof(cn) - 1] = 0;

  bool isThr = !strcmp(cn, "set_thresholds");
  if (isThr || !strcmp(cn, "set_mode")) {
    if (applyParams(d, &err, isThr ? 1 : 2)) { publishConfig(); ack(true, cn); }
    else ack(false, cn, err);

  } else if (!strcmp(cn, "get_config")) {
    publishConfig();
    ack(true, cn);

  } else if (!strcmp(cn, "reboot")) {
    ack(true, cn);
    mqtt.loop();
    delay(300);
    ESP.restart();

  } else if (!strcmp(cn, "inject")) {
    // Outil de test : force la lecture d'un secteur pendant "ms" ms (0 = annuler)
    // ex. {"cmd":"inject","sensor":"c","value":-50,"ms":5000}
    const char* s = d["sensor"] | "";
    int i = (s[0] && !s[1]) ? (s[0] == 'g' ? 0 : s[0] == 'c' ? 1 : s[0] == 'd' ? 2 : -1) : -1;
    float v = 0, ms = 0;
    int rv = getNum(d, "value", v), rm = getNum(d, "ms", ms);
    if (i < 0) err = "capteur_inconnu";
    else if (rv == 0 || rm == 0) err = "champ_manquant";
    else if (rv < 0 || rm < 0) err = "type_invalide";
    else if (v < -1000 || v > 10000 || ms < 0 || ms > 30000) err = "valeur_hors_limites";
    if (err) {
      ack(false, cn, err);
    } else {
      forcedVal[i] = v;
      forcedOn[i] = ms > 0;
      forcedUntil[i] = millis() + (unsigned long)ms;
      ack(true, cn);
    }

  } else if (!strcmp(cn, "net_cut")) {
    // Outil de test : coupe la liaison MQTT pendant "ms" ms (perte réseau simulée)
    // ex. {"cmd":"net_cut","ms":15000}. Le testament MQTT publie "offline".
    float ms = 0;
    int rm = getNum(d, "ms", ms);
    if (rm == 0) err = "champ_manquant";
    else if (rm < 0) err = "type_invalide";
    else if (ms < 1000 || ms > 60000) err = "valeur_hors_limites";
    if (err) {
      ack(false, cn, err);
    } else {
      ack(true, cn);
      mqtt.loop();
      netBlockedUntil = millis() + (unsigned long)ms;
      net.stop();  // fermeture brutale : le broker publie le testament
    }

  } else {
    ack(false, cn, "commande_inconnue");
  }
}

void initNetwork() {
  WiFi.begin("Wokwi-GUEST", "", 6);
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setSocketTimeout(2);
  mqtt.setBufferSize(512);
  mqtt.setCallback(onMessage);
}

// À appeler à chaque tour de loop() : connexion, reconnexion avec attente croissante, réception
void serviceNetwork() {
  static unsigned long nextTry = 0, retryMs = 5000;
  static bool wifiWas = false, mqttWas = false;

  bool w = WiFi.status() == WL_CONNECTED;
  if (w != wifiWas) { wifiWas = w; Serial.println(w ? "[WIFI] connecte" : "[WIFI] perdu"); }
  bool m = mqtt.connected();
  if (m != mqttWas) { mqttWas = m; Serial.println(m ? "[MQTT] connecte" : "[MQTT] deconnecte (alertes locales actives)"); }

  if (!w) return;
  if ((long)(netBlockedUntil - millis()) > 0) return;  // coupure simulée en cours

  if (!m) {
    if ((long)(millis() - nextTry) >= 0) {
      nextTry = millis() + retryMs;
      String id = "radar-" + String((uint32_t)ESP.getEfuseMac(), HEX) + String(random(65535), HEX);
      // Testament MQTT : le broker publie "offline" si l'appareil disparaît
      if (mqtt.connect(id.c_str(), NULL, NULL, TOPIC_STATUS, 0, true, "{\"etat\":\"offline\"}")) {
        retryMs = 5000;
        mqtt.publish(TOPIC_STATUS, "{\"etat\":\"online\"}", true);
        mqtt.subscribe(TOPIC_CFG);
        mqtt.subscribe(TOPIC_CMD);
        subscribedAt = connectedAt = millis();
        cfgReceived = false;
      } else {
        retryMs = retryMs * 2 > 30000 ? 30000 : retryMs * 2;  // attente croissante, plafonnée à 30 s
      }
    }
    return;
  }

  mqtt.loop();

  // Aucun message de config retenu reçu après 3 s : on publie la configuration actuelle
  if (!cfgReceived && millis() - connectedAt > 3000) {
    publishConfig();
    cfgReceived = true;
  }
}
