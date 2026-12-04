# Smart Assistive Radar
Prototype IoT à trois capteurs ultrasoniques et alertes directionnelles.

## Démarrage local (Windows)
Extraire le ZIP, ouvrir le dossier dans VS Code, puis dans le terminal :

```powershell
python -m http.server 8000 --directory dashboard
```
Ouvrir http://localhost:8000. Le mode local fonctionne sans Internet. Modifier les trois curseurs et activer le son (casque recommandé). Ctrl+C arrête le serveur.

## Wokwi
Créer un projet ESP32 Arduino sur https://wokwi.com, copier les fichiers du dossier firmware (sketch.ino, diagram.json, libraries.txt et les quatre fichiers .h). Ajouter PubSubClient si nécessaire. Modifier TOPIC dans mqtt_client.h avec un identifiant unique et saisir le même topic dans le dashboard. Lancer la simulation puis cliquer sur Connexion MQTT. Modifier les distances en cliquant sur les capteurs. Le moniteur série affiche le JSON. Internet est nécessaire pour MQTT et le chargement de mqtt.js. Broker public non authentifié : aucune donnée sensible.

## Répartition
M1 : diagram.json, sensors.h. M2 : detection.h, alerts.h. M3 : mqtt_client.h, dashboard/mqtt.js. M4 : index.html, style.css, dashboard.js. M5 : audio.js, intégration, tests et déploiement. sketch.ino est le point d'intégration partagé.

## Déploiement
Publier le contenu du dossier dashboard sur un hébergement statique HTTPS (par exemple GitHub Pages via une branche dédiée). Aucun backend nécessaire. Historique en mémoire uniquement.

## Limites
Les ultrasons ne sont pas un radar réel. Seuils expérimentaux, pas de certification. Une mesure -1 indique une absence d'écho, pas une zone libre. Les buzzers simulent la direction; le navigateur utilise HRTF. Sur matériel physique, prévoir adaptation de niveau 5 V vers 3,3 V pour ECHO. Les reconnexions MQTT peuvent bloquer brièvement le firmware. Le circuit et le firmware doivent être validés dans Wokwi; le broker et le son navigateur doivent être testés en conditions réelles.
