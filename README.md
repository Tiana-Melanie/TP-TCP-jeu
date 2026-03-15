# Jeu Client-Serveur TCP en C

## Description

Ce projet implémente un **jeu simple basé sur une architecture client-serveur** en utilisant le **protocole TCP** et l'**API Socket POSIX** en langage C.

L'objectif de ce projet est de comprendre comment deux processus peuvent communiquer à travers un réseau en utilisant des **sockets TCP**, qui permettent une communication **fiable et orientée connexion**.

Ce projet a été réalisé dans le cadre du module **Systèmes et Réseaux – Licence Informatique (Université Toulouse III)**.

---

## Technologies utilisées

* **Langage :** C
* **API réseau :** POSIX Socket API
* **Protocole :** TCP
* **Système :** Linux / Unix
* **Compilation :** Makefile

---

## Concepts abordés

Ce projet permet de mettre en pratique plusieurs notions importantes :

* Architecture **client / serveur**
* Création et gestion de **sockets TCP**
* Établissement d'une **connexion réseau**
* Envoi et réception de données
* Programmation réseau en langage C

Fonctions principales utilisées :

```
socket()
bind()
listen()
accept()
connect()
send()
recv()
close()
```

---

## Structure du projet

```
TP-TCP-jeu/
│
├── client.c         # Programme client
├── serveur1.c       # Programme serveur en mode itératif
├── serveur2.c       # Programme serveur version concurente
├── Makefile         # Compilation du projet
├── sortie_console.c # Résultat
├── tresor.c         # logique du jeu
├── test-jeu-centralise.c       # version simple du jeu qui tourne en local
└── README.md        # Documentation
```

---

## Compilation

Pour compiler le projet :

```
make
```

Cette commande génère les exécutables :

```
serveur1
serveur2
client
```

---

## ▶️ Exécution du programme

### 1️⃣ Lancer le serveur

Dans un premier terminal :

```
./serveur1
```

Le serveur démarre et attend la connexion d’un client sur le port **5000**.

---

### 2️⃣ Lancer le client

Dans un second terminal :

```
./client 127.0.0.1 5000
```

* `127.0.0.1` correspond à **localhost (la machine locale)**.
* `5000` correspond au **port utilisé par le serveur**.

---

## 🔄 Fonctionnement

1. Le serveur crée une socket TCP.
2. Il associe la socket à un port avec `bind()`.
3. Le serveur écoute les connexions entrantes avec `listen()`.
4. Lorsqu’un client se connecte, la connexion est acceptée avec `accept()`.
5. Le client et le serveur échangent ensuite des messages via `send()` et `recv()`.

---

## 🎯 Objectifs pédagogiques

* Comprendre le fonctionnement du protocole **TCP**
* Implémenter une architecture **client-serveur**
* Utiliser l'**API Socket POSIX**
* Développer des applications réseau en C

---

## 👩‍💻 Auteur

**Tiana-Melanie Rabarison**
Licence Informatique – Université Toulouse III

---

## 📜 Licence
Projet réalisé dans un cadre pédagogique.