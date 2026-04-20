#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "player.h"
#include "card.h"


int main(){

	Card* all_card = NULL;                      // array 19 types cards
	Card* deck = NULL;                         // array deck

    int nbPlayers = askNumberPlayers();
    
    Player* players = malloc(sizeof(Player) * nbPlayers);
	if(players == NULL){
		printf("error allocation\n");			// How to manage that?
		return 1;
	}
    initPlayers(nbPlayers, players);

	All_card(&all_card);                    // Creates the 19 cards
	Deck(all_card, &deck, 1);					// Creates the deck
	
	srand(time(NULL));
	MixAllCard(deck, 1);                           //Mix Deck
	
	//PrintDeckTest(deck);                    // function print test
	
	game(1, deck, nbPlayers, players);

	free(players);
    
    return 0;
}
