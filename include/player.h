#ifndef PLAYER_H
#define PLAYER_H

typedef struct{
    char pseudo[50];
    int score;
    char hand[7];
    int nbCards;
    int moveBack;    // 0 (False) : player continue the set | 1 (True) : else
} Player;   

int askNumberPlayers();

void initPlayers(int NbPlayers, Player* tab);


#endif
