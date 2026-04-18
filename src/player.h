#ifndef PLAYER_H
#define PLAYER_H

typedef struct{
    char pseudo[50];
    int score;
    int hand[7];
    int moveBack;    // 0 (False) : player continue the set | 1 (True) : else
} Player;   

int askNumberPlayers();

void initPlayers(int NbPlayers, Player* tab);


#endif PLAYER_H
