#ifndef PLAYER_H
#define PLAYER_H

typedef struct{
    char pseudo[50];
    int gameScore;
    int setScore;
    char** hand;
    int nbCards;
    int moveBack;    // 0 (False) : player continue the set | 1 (True) : else
} Player;   

int askNumberPlayers();

void initPlayers(int nbPlayers, int nbDecks, Player* tab);

char askCardPlayer(char* pseudo);


#endif
