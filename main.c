#include <stdio.h>
#include <stdlib.h>
#include "player.h"
#include "card.h"



int main(){


    int nbPlayers = askNumberPlayers();
    
    Player* players = malloc(sizeof(Player) * nbPlayers);
	if(players == NULL){
		printf("error allocation\n");			// How to manage that?
		return 1;
	}
    initPlayers(nbPlayers, players);

	game(1, deck, nbPlayers, players);

	free(players);
    
    return 0;
}
