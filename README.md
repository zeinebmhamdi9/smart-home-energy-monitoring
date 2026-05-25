# Smart Home Energy Monitoring System

## Description

Ce projet IoT permet de surveiller la consommation énergétique des appareils électroménagers en temps réel à l’aide d’un ESP32.

Les données sont collectées via un capteur simulé sur Wokwi puis envoyées vers ThingsBoard via MQTT.

Le système déclenche automatiquement des alertes Telegram lorsque la consommation dépasse un seuil critique.

---

## Fonctionnalités

- Surveillance énergétique temps réel
- Simulation ESP32 avec Wokwi
- Communication MQTT
- Dashboard ThingsBoard
- Alertes Telegram
- Chiffrement XOR + Base64
- Analyse réseau avec Wireshark

---

## Technologies utilisées

- ESP32
- Wokwi
- MQTT
- ThingsBoard
- Telegram Bot API
- VSCode PlatformIO
- Wireshark

---

## Architecture du système

ESP32 → MQTT → ThingsBoard → Rule Chain → Telegram

---

## Sécurité

- Chiffrement des données avant transmission
- Authentification avec Access Token
- Analyse des paquets MQTT avec Wireshark

---

## Structure du projet

- wokwi/ : simulation ESP32
- thingsboard/ : Rule Chain et scripts
- images/ : captures d’écran
- presentation.pptx : présentation du projet

---

## Lien Wokwi

(https://wokwi.com/projects/464947859531086849)

---

## Auteur

Zeineb Ai