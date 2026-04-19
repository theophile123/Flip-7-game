#include <stdio.h>
#include <stdlib.h>

#include "player.h"
#include "card.h"


int main(){

	Card* all_card = NULL;                      // tab 19 types cards
	Card* deck = NULL;                         // tab deck

    int n = askNumberPlayers();
    
    Player* tab = malloc(sizeof(Player) * n);
	if(tab == NULL){
		printf("error allocation\n");			// How to manage that?
		return 1;
	}
    initPlayers(n, tab);

	
	All_card(&all_card);                    // Creates the 19 cards
	Deck(all_card, &deck);					// Creates the deck
	PrintDeckTest(deck);                    // function print test

	free(tab);

    return 0;
}