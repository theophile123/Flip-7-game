#include <stdio.h>
#include <stdlib.h>
#include "src/player.h"



int main(){


    int n = askNumberPlayers();
    
    Player* tab = malloc(sizeof(Player) * n);
	if(tab == NULL){
		printf("error allocation\n");			// How to manage that?
		return 1;
	}
    initPlayers(n, tab);

	free(tab);
    
    return 0;
}
