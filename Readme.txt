# Servuer-web-C-

Ce projet est un serveur web minimaliste écrit en C++. Il permet d’héberger et de servir des fichiers statiques via le protocole HTTP sur le port de votre choix. Il est idéal pour comprendre les bases d’un serveur web, la gestion des sockets en C++ et l’implémentation du protocole HTTP.

## Fonctionnalités

- Gestion des connexions TCP/IP
- Réponse aux requêtes HTTP GET
- Serveur multithread pour gérer plusieurs clients simultanés
- Paramétrage facile du port d’écoute
- Configuration du dossier racine des fichiers à servir
- Log des accès clients en console

## Prérequis

- Un compilateur C++ moderne (g++ recommandé)
- Make (facultatif)

## Installation

Clonez le dépôt :

```bash
git clone https://github.com/cyber-pnl/Servuer-web-C-.git
cd Servuer-web-C-
```

Compilez le serveur :

```bash
g++ -std=c++11 -o serveur main.cpp
```
> Remarque : Adaptez la commande à vos fichiers sources si le serveur est réparti sur plusieurs fichiers.

## Utilisation

Lancez le serveur en choisissant un port et un dossier à servir :

```bash
./serveur <PORT> <DOSSIER_RACINE>
```

Exemple :

```bash
./serveur 8080 public_html
```

Le serveur servira maintenant les fichiers du dossier `public_html` sur le port `8080`.

## Tests

Vous pouvez consulter votre site sur `http://localhost:8080` depuis votre navigateur.


