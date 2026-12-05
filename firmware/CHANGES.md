# Changes to smart-assistive-radar (Wokwi project)

Replace these files in Wokwi (keep wokwi-project.txt as is):

| File | Change |
| --- | --- |
| diagram.json | Added the third HC-SR04 (s2: TRIG 32, ECHO 33). The right sector was not wired, so it always read "no echo". |
| libraries.txt | Added ArduinoJson@6.21.5 (command parsing and validation). |
| mqtt_client.h | Command channel (cmd), acknowledgements (ack), status with MQTT last will, retained config for restart recovery, reconnect back-off, test hooks (inject, net_cut). |
| sensors.h | Reading validation: -1 = no echo or out of range, -2 = inconsistent (negative, NaN, under 2 cm). Test injection. |
| detection.h | Thresholds moved into a configurable Config (danger, warning, range, silent). |
| alerts.h | Buzzers follow the configured thresholds; silent mode. |
| sketch.ino | Telemetry adds mode, defaut, seq, t (fields g, c, d, alerte, niveau unchanged). Sensor fault detection (3 inconsistent readings in a row). |

Topics (DEVICE_ID in mqtt_client.h must be unique to your group and identical in the dashboard):

- assistive-radar/<id>/telemetry : device -> dashboard, every 500 ms
- assistive-radar/<id>/status : {"etat":"online"|"offline"}, retained, offline sent by MQTT last will
- assistive-radar/<id>/cmd : dashboard -> device, never retained
- assistive-radar/<id>/ack : {"ok":true|false,"cmd":"...","err":"..."}
- assistive-radar/<id>/config : current thresholds and mode, retained, restored after a restart

Commands (JSON on the cmd topic):

- {"cmd":"set_thresholds","danger":40,"warning":90,"range":180}
- {"cmd":"set_mode","mode":"normal"} or "silencieux"
- {"cmd":"get_config"}
- {"cmd":"reboot"}
- Test hook: {"cmd":"inject","sensor":"c","value":-50,"ms":5000} (sensor g, c or d)
- Test hook: {"cmd":"net_cut","ms":15000}

Error codes in ack: json_invalide, message_trop_long, champ_manquant, type_invalide, commande_inconnue, seuils_incoherents, mode_inconnu, capteur_inconnu, valeur_hors_limites.
