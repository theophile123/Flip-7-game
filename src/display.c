#include <stdio.h>

#include "display.h"

void displayPlayerHand(Player* p){
    printf("\n%s : ", p->pseudo);
            for(int card = 0; card < p->nbCards ; card++){
                printf("%s ", p->hand[card]->display);     
            }
            printf("\n");
}

void displayScore(Player* p){
    printf("\nScore de %s : %d\n", p->pseudo, p->gameScore);
}

void displayWinner(Player* winner){
    printf("\n%s gagne la partie avec %d points !\n", winner->pseudo, winner->gameScore);
}