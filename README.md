# 🃏 FlipTech

*(🇬🇧 [Read this documentation in English](README.en.md))*

Bienvenue dans **FlipTech** ! Ce projet est une adaptation en langage C du jeu de cartes **Flip7**, conçue pour être jouée directement dans votre terminal.

## ✨ Fonctionnalités

* **Multijoueur sans limite 👥 :** Jouez de 2 à X joueurs ! Le jeu s'adapte intelligemment et ajoute automatiquement des paquets de cartes supplémentaires si vous êtes nombreux.
* **Une belle interface visuelle 🖥️ :** Le jeu dispose d'une interface visuelle agréable et utilise des couleurs pour vous aider à repérer vos bonus au premier coup d'œil.
* **Tableau de bord en temps réel 🔍 :** Suivez facilement qui est éliminé, qui a passé son tour, et voyez les scores grimper en direct grâce au résumé de la manche.
* **Statistiques de pioche en direct 📊 :** Un algorithme calcule et affiche en temps réel les probabilités de piocher chaque carte restante dans le paquet pour vous aider à prendre la bonne décision !
* **Sauvegarde des scores 💾 :** À la fin de la partie, vous avez la possibilité d'exporter et d'enregistrer le classement final dans un fichier texte de votre choix.
* **Arbitre automatique ⚖️ :** Le jeu gère tout pour vous : la distribution, le calcul des combos, et même les égalités en fin de partie !
* **Installation facile ✅ :** Un système automatisé (`Makefile`) est inclus pour que n'importe qui puisse compiler et lancer le jeu en deux commandes.

## 📜 Règles du Jeu

Le but est d'être le premier joueur à atteindre **200 points**.

### Déroulement d'une manche
1. Chaque joueur commence avec une carte visible.
2. À votre tour, vous avez deux choix :
   * **Tirer (o) :** Vous piochez une nouvelle carte.
   * **S'arrêter (n) :** Vous conservez votre score actuel et attendez la fin de la manche.

### Les Cartes
* **Chiffres (0 à 12) :** Rapportent leur valeur en points.
* **Bonus (+2, +4, +6, +8, +10) :** S'ajoutent directement au score total de la manche.
* **Multiplicateur (x2) :** Double la somme de toutes vos cartes "Chiffres".

### Élimination
* **Doublon :** Si vous piochez un **Chiffre** que vous possédez déjà, vous perdez la manche et votre score tombe à **0** pour ce tour.

### Flip 7
* **Flip 7 :** Si vous réussissez à accumuler **7 chiffres différents**, vous gagnez immédiatement la manche avec un **bonus de +15 points**.

### Fin de partie
* Le jeu s'arrête dès qu'un joueur atteint 200 points ou si la pioche est vide. En cas d'égalité pour la première place, une manche supplémentaire est lancée.
* Le joueur avec le plus de points gagne la parie.

## 📸 Captures d'écran

**En pleine partie (Calcul des probabilités et affichage de la main) :**
<p align="center">
  <img src="assets/InGame.png" alt="Aperçu d'une partie en cours de FlipTech" width="800"/>
</p>

**Écran de fin de partie et menu de sauvegarde des scores :**
<p align="center">
  <img src="assets/EndGame.png" alt="Écran de fin de partie de FlipTech avec le podium" width="800"/>
</p>

## 🛠️ Prérequis

Pour compiler et lancer ce jeu, vous devez disposer de :
* Un environnement Linux, macOS, ou WSL (Windows Subsystem for Linux).
* Le compilateur **GCC** (`sudo apt install gcc`).
* L'utilitaire **Make** (`sudo apt install make`).

## 🚀 Installation et Lancement

1. **Cloner le projet :**
```bash
git clone https://github.com/Project-MI-1-A-Flip7-GAME/Projet-MI-A.git
cd Projet-MI-A
```

2. **Compiler le programme :**
```bash
make
```

3. **Lancer le jeu :**
```bash
./Flip7
```

## 📂 Architecture du dossier

* `src/` : Fichiers sources (`.c`) contenant la logique métier.
* `include/` : Fichiers d'en-tête (`.h`) contenant les structures et prototypes.
* `main.c` : Code principal.
* `Makefile` : Script de compilation automatisé.
* `rapport.pdf` : Rapport de projet détaillant l'organisation, la répartition du travail et les défis techniques.
* `.gitignore` : Configuration pour exclure les fichiers binaires du dépôt.

## 👥 Auteurs

* **Théophile**
* **Yanis**
* **Kilian**

---
*Projet réalisé dans le cadre du module Informatique2 à CyTech - 2026.*
