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

void displayPlayersStatus(int nbPlayers, Player* player, const Player* currentWinner);
    
void displayPlayerHand(const Player *player);

void displayWinner(const Player* winner);

void displayRules();

void displayMenu();

void displayHeaderInGame(int nbSet, int remainingCards);

void displayStats(const float* stats, const Card* all_card);

void displayHeader();

void displayEndGames(const Player* player, int nbPlayers);

#endif
