#ifndef DISPLAY_H
#define DISPLAY_H

#include "player.h"

#define RESET        "\x1b[0m"        // reset color
#define BOLD         "\x1b[1m"        // bold text
#define BLUE         "\x1b[34m"       // Numbers cards
#define YELLOW       "\x1b[33m"       // Bonus/Multiplicater cards
#define RED          "\x1b[31m"       // For eliminated players
#define GREEN        "\x1b[32m"       // For active players
#define GOLD         "\033[93m"
#define GREY         "\033[90m"
#define CLEAR_SCREEN() printf("\e[1;1H\e[2J");   // For clear terminal

void displayPlayersStatus(int nbPlayers, Player* player, Player* currentWinner);
    
void displayPlayerHand(Player *player);

void displayWinner(Player* winner);

void displayRules();

void displayMenu();

void displayHeader(int nbSet, int remainingCards);

void displayStats(float* stats, Card* all_card);

#endif