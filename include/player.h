#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

#define MAX_CARDS(decks) (7+(6*(decks)))

typedef struct{
    char pseudo[50];
    int gameScore;
    int setScore;
    Card** hand;
    int nbCards;
    int isEliminated;    // 0 (False) : player continue the set | 1 (True) : else
} Player;   

int askNumberPlayers();

void initPlayers(int nbPlayers, int nbDecks, Player* tab);

char askCardPlayer(char* pseudo);

int askMainMenu();


#endif
