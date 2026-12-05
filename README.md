<div align="center">

<img src="assets/banner.svg" alt="Smart Assistive Radar" width="100%" />

# Smart Assistive Radar

### IoT · Embedded Systems · Real-Time Monitoring · 3D Spatial Audio

![ESP32](https://img.shields.io/badge/ESP32-Embedded-00979D?style=flat-square) ![C++](https://img.shields.io/badge/C%2B%2B-Arduino-00599C?style=flat-square) ![MQTT](https://img.shields.io/badge/MQTT-IoT-660066?style=flat-square) ![JavaScript](https://img.shields.io/badge/JavaScript-Web-F7DF1E?style=flat-square) ![Wokwi](https://img.shields.io/badge/Wokwi-Simulation-22C55E?style=flat-square)

<img src="assets/radar.gif" alt="Illustration animée du radar" width="720" />

*Illustration du principe de détection — simulation visuelle.*

</div>

## 01 · Présentation du projet

**Smart Assistive Radar** est un prototype de système intelligent d'assistance à la mobilité, conçu pour détecter les obstacles environnants et informer l'utilisateur de leur proximité et de leur direction à travers des alertes sonores adaptatives.

Le système repose sur un ESP32 associé à trois capteurs ultrasoniques, une communication IoT via MQTT et une interface web permettant la visualisation des obstacles en temps réel.

Le projet est réalisable sans matériel physique grâce à l'environnement de simulation Wokwi : https://wokwi.com/projects/482567074880005121

## 02 · Objectifs

- Détecter les obstacles dans trois directions : gauche, centre et droite.
- Mesurer les distances en temps réel.
- Identifier les situations présentant un danger.
- Générer des alertes sonores adaptées à la proximité des obstacles.
- Transmettre les données via le protocole MQTT.
- Visualiser les obstacles sur un radar interactif.
- Exploiter la spatialisation sonore 3D pour faciliter l'identification de la direction des obstacles.

## 03 · Architecture du système

<div align="center">
<img src="assets/pipeline.gif" alt="Circulation animée des données dans le système" width="100%" />
</div>

```mermaid
flowchart TD
    A[Capteur gauche] --> D[ESP32]
    B[Capteur centre] --> D
    C[Capteur droite] --> D
    D --> E[Algorithme de détection]
    E --> F[Buzzer gauche]
    E --> G[Buzzer droite]
    E --> H[Broker MQTT HiveMQ]
    H --> I[Dashboard Web]
    I --> J[Radar dynamique]
    I --> K[Historique des distances]
    I --> L[Audio spatial 3D]
    classDef sensor fill:#123b4a,stroke:#22d3ee,color:#ffffff
    classDef compute fill:#172554,stroke:#60a5fa,color:#ffffff
    classDef output fill:#143b32,stroke:#34d399,color:#ffffff
    class A,B,C sensor
    class D,E,H,I compute
    class F,G,J,K,L output
```

L'architecture est organisée autour de quatre couches :

- **Perception :** acquisition des distances à travers les capteurs ultrasoniques.
- **Traitement embarqué :** analyse des distances et génération des alertes.
- **Communication IoT :** transmission des données via WiFi et MQTT.
- **Visualisation :** dashboard web et spatialisation sonore.

## 04 · Technologies utilisées

| Composant | Technologie |
|---|---|
| Microcontrôleur | ESP32 |
| Capteurs | HC-SR04 |
| Actionneurs | Deux buzzers |
| Simulation | Wokwi |
| Firmware | C++ / Arduino |
| Communication | MQTT / WiFi |
| Bibliothèque MQTT embarquée | PubSubClient |
| Broker MQTT | HiveMQ |
| Frontend | HTML, CSS, JavaScript |
| Visualisation | Canvas API |
| Communication web | MQTT.js / WebSocket |
| Audio 3D | Web Audio API / HRTF |
| Versionnement | Git / GitHub |

## 05 · Fonctionnalités principales

### Détection multidirectionnelle

Trois capteurs ultrasoniques permettent de mesurer la distance des obstacles situés à gauche, au centre et à droite de l'utilisateur.

<img src="assets/detection.svg" alt="Schéma de détection dans trois directions" width="100%" />

### Classification des risques

| Distance | Niveau de risque | Couleur |
|---|---|---|
| > 200 cm | Zone libre | 🟢 Vert |
| 100 – 200 cm | Attention | 🟡 Jaune |
| 50 – 100 cm (exclu) | Avertissement | 🟠 Orange |
| < 50 cm | Danger | 🔴 Rouge |

### Alertes sonores adaptatives

Les deux buzzers permettent de signaler la direction des obstacles. La cadence des alertes augmente lorsque la distance diminue.

### Dashboard interactif

L'interface web propose :

- Un radar dynamique.
- L'affichage des distances.
- La visualisation des niveaux de danger.
- Un historique des mesures.
- Un mode de simulation locale.
- Une connexion MQTT.
- Un système d'alertes sonores spatialisées.

### Audio spatial 3D

La Web Audio API permet de simuler la provenance spatiale des alertes sonores selon la position des obstacles.

L'utilisation d'un casque audio est recommandée pour la démonstration.

## 06 · Structure du repository

```text
Smart-Assistive-Radar/
│
├── firmware/
│   ├── sketch.ino
│   ├── diagram.json
│   ├── libraries.txt
│   ├── sensors.h
│   ├── detection.h
│   ├── alerts.h
│   └── mqtt_client.h
│
├── dashboard/
│   ├── index.html
│   ├── style.css
│   ├── dashboard.js
│   ├── mqtt.js
│   └── audio.js
│
├── docs/
│   └── architecture.md
│
├── tests/
│   └── test_scenarios.md
│
└── README.md
```

## 07 · Installation et exécution

### Prérequis

- Git
- Python 3
- Visual Studio Code
- Navigateur web moderne
- Compte Wokwi

### Cloner le repository

```bash
git clone https://github.com/ijlal-sellak/Smart-Assistive-Radar.git
cd Smart-Assistive-Radar
```

### Lancer le dashboard en local

```bash
python -m http.server 8000 --directory dashboard
```

Accéder à l'interface :

```text
http://localhost:8000
```

Le mode de simulation locale permet de tester l'interface indépendamment de Wokwi.

### Lancer la simulation Wokwi

1. Accéder à https://wokwi.com.
2. Créer un projet ESP32.
3. Importer les fichiers du dossier `firmware`.
4. Installer la bibliothèque `PubSubClient`.
5. Démarrer la simulation.
6. Modifier les distances des capteurs.
7. Observer les résultats dans le moniteur série.

### Configuration MQTT

```text
Broker : broker.hivemq.com
Port MQTT : 1883
Topic : assistive-radar/demo-change-me/telemetry
```

Il est recommandé de remplacer le topic de démonstration par un identifiant unique, identique dans le firmware et le dashboard.

Pour connecter le dashboard :

1. Démarrer la simulation Wokwi.
2. Lancer le dashboard local.
3. Renseigner le topic MQTT.
4. Cliquer sur « Connexion MQTT ».
5. Modifier les distances dans Wokwi et vérifier leur réception.

## 08 · Format des données

Les mesures sont générées au format JSON.

```json
{
  "g": 25.2,
  "c": 151.3,
  "d": 355.0,
  "alerte": "gauche",
  "niveau": "danger"
}
```

| Champ | Description |
|---|---|
| `g` | Distance à gauche en cm |
| `c` | Distance au centre en cm |
| `d` | Distance à droite en cm |
| `alerte` | Direction de l'obstacle prioritaire |
| `niveau` | Niveau de danger détecté |

## 09 · Répartition du travail

| Membre | Responsabilité | Module |
|---|---|---|
| Membre 1 | Système embarqué et capteurs | Firmware / Wokwi |
| Membre 2 | Détection et alertes sonores | Detection / Alerts |
| Membre 3 | Communication IoT et Cloud | MQTT / WiFi |
| Membre 4 | Interface et visualisation | Dashboard |
| Membre 5 | Audio 3D, intégration et déploiement | Spatial Audio |

## 10 · Organisation Git

| Branche | Responsabilité |
|---|---|
| `main` | Version principale |
| `feature/embedded-sensors` | Capteurs et simulation |
| `feature/obstacle-detection` | Détection et alertes |
| `feature/mqtt-cloud` | Communication IoT |
| `feature/dashboard` | Interface web |
| `feature/spatial-audio` | Audio 3D |

Chaque membre développe son module sur une branche dédiée avant son intégration dans la branche principale via une Pull Request.

## 11 · Planning

| Phase | Jour 1 | Jour 2 |
|---|---|---|
| Système embarqué | Développement | Validation |
| Détection et alertes | Implémentation | Tests |
| Communication MQTT | Configuration | Intégration |
| Dashboard | Développement | Connexion et validation |
| Audio 3D | Implémentation | Intégration |
| Documentation | Architecture | Finalisation |

## 12 · État d'avancement

- [x] Architecture du projet
- [x] Développement du firmware
- [x] Création du circuit Wokwi
- [x] Compilation du programme ESP32
- [x] Acquisition des distances
- [x] Détection et classification des obstacles
- [x] Génération des messages JSON
- [x] Développement du dashboard
- [x] Exécution du dashboard en local
- [x] Connexion du dashboard au broker MQTT
- [ ] Validation de la transmission Wokwi vers le dashboard
- [ ] Validation complète des buzzers
- [ ] Validation de la spatialisation sonore 3D
- [ ] Tests d'intégration complets
- [ ] Déploiement du dashboard
- [ ] Finalisation du rapport technique

**Statut global : prototype fonctionnel — intégration et validation en cours.**

## 13 · Résultats expérimentaux

Un premier test réalisé dans Wokwi a permis d'obtenir les mesures suivantes :

| Capteur | Distance | Niveau |
|---|---|---|
| Gauche | 25.2 cm | 🔴 Danger |
| Centre | 151.3 cm | 🟡 Attention |
| Droite | 355.0 cm | 🟢 Zone libre |

L'algorithme identifie correctement l'obstacle situé à gauche comme obstacle prioritaire.

## 14 · Limites et perspectives

Le projet constitue une preuve de concept académique.

Les capteurs ultrasoniques représentent les fonctionnalités de détection d'un radar, sans constituer un véritable radar physique. Les buzzers simulent les alertes directionnelles, tandis que la spatialisation sonore est réalisée dans le navigateur.

Les perspectives d'amélioration comprennent :

- Intégration d'un véritable radar mmWave.
- Déploiement sur un ESP32 physique.
- Ajout d'un système de stockage des données.
- Sécurisation des communications MQTT.
- Fusion de plusieurs sources de données.
- Intégration d'algorithmes d'intelligence artificielle.
- Développement d'un dispositif portable.

> [!WARNING]
> Le prototype n'est pas un dispositif d'assistance certifié et ne doit pas être utilisé comme unique moyen de détection des dangers en situation réelle.

## 15 · Contexte académique

Projet réalisé dans le cadre d'un travail collaboratif portant sur l'Internet des objets, les systèmes embarqués et les technologies intelligentes d'assistance.

---

<div align="center">

**Smart Assistive Radar — Intelligent obstacle detection for safer mobility.**

</div>
