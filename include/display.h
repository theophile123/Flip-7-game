#ifndef DISPLAY_H
#define DISPLAY_H

#include "player.h"

#define RESET        "\x1b[0m"        // reset color
#define BOLD         "\x1b[1m"        // bold text
#define BLUE         "\x1b[34m"       // Numbers cards
#define YELLOW       "\x1b[33m"       // Bonus/Multiplicater cards
#define RED          "\x1b[31m"       // For eliminated players
#define GREEN        "\x1b[32m"       // For active players
#define CLEAR_SCREEN "\e[1;1H\e[2J"   // For clear terminal

void displayPlayersStatus(int nbPlayers, Player* player);
    
void displayPlayerHand(Player *player);

void displayScore(Player* p);

void displayWinner(Player* winner);

void displayRules();

void displayMenu();

#endif