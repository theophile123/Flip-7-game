# 🃏 FlipTech

*(🇫🇷 [Lire cette documentation en français](README.md))*

Welcome to **FlipTech**! This project is a C-language adaptation of the **Flip7** card game, designed to be played directly in your terminal.

## ✨ Features

* **Unlimited Multiplayer 👥:** Play with 2 to X players! The game intelligently adapts and automatically adds extra decks if there are many players.
* **Beautiful Visual Interface 🖥️:** The game features a pleasant visual interface and uses colors to help you spot your bonuses at a glance.
* **Real-Time Dashboard 🔍:** Easily track who is eliminated, who has passed their turn, and watch scores climb live thanks to the round summary.
* **Live Draw Statistics 📊:** An algorithm calculates and displays real-time probabilities for drawing each remaining card in the deck, helping you make the right strategic decision!
* **Score Saving 💾:** At the end of the game, you can choose to export and save the final leaderboard into a text file of your choice.
* **Automatic Referee ⚖️:** The game handles everything for you: dealing, calculating combos, and even end-game ties!
* **Easy Setup ✅:** An automated system (`Makefile`) is included so anyone can compile and launch the game in two commands.

## 📜 Game Rules

The goal is to be the first player to reach **200 points**.

### How a round works
1. Each player starts with one visible card.
2. On your turn, you have two choices:
   * **Hit (o):** You draw a new card.
   * **Stand (n):** You keep your current score and wait for the end of the round.

### The Cards
* **Numbers (0 to 12):** Worth their face value in points.
* **Bonus (+2, +4, +6, +8, +10):** Added directly to the total score of the round.
* **Multiplier (x2):** Doubles the sum of all your "Number" cards.

### Elimination
* **Duplicate:** If you draw a **Number** that you already have, you lose the round and your score drops to **0** for this turn.

### Flip 7
* **Flip 7:** If you manage to collect **7 different numbers**, you immediately win the round with a **+15 point bonus**.

### End of Game
* The game ends as soon as a player reaches 200 points or if the deck is empty. In case of a tie for first place, an additional round is launched.
* The player with the most points wins the game.

## 📸 Screenshots

**In-Game (Probability calculations and hand display):**
<p align="center">
  <img src="assets/InGame.png" alt="In-game preview of FlipTech" width="800"/>
</p>

**End of Game screen and score saving menu:**
<p align="center">
  <img src="assets/EndGame.png" alt="End of game screen with podium in FlipTech" width="800"/>
</p>

## 🛠️ Prerequisites

To compile and run this game, you will need:
* A Linux, macOS, or WSL (Windows Subsystem for Linux) environment.
* **GCC** compiler (`sudo apt install gcc`).
* **Make** utility (`sudo apt install make`).

## 🚀 Installation and Launch

1. **Clone the project:**
```bash
git clone https://github.com/Project-MI-1-A-Flip7-GAME/Projet-MI-A.git
cd Projet-MI-A
```

2. **Compile the program:**
```bash
make
```

3. **Run the game:**
```bash
./Flip7
```


## 📂 Project Structure

* `src/`: Source files (`.c`) containing the game logic.
* `include/`: Header files (`.h`) containing structures and prototypes.
* `main.c`: Principal code.
* `Makefile`: Automated build script.
* `rapport.pdf`: Project report detailing organization, task distribution, and technical challenges.
* `.gitignore`: Configuration to exclude binary files from the repository.

## 👥 Authors

* **Théophile**
* **Yanis**
* **Kilian**

---
*Developed for the Informatique2 module in Cytech - 2026.*
