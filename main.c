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

	// How to manage that?
	if(players == NULL){
		printf("error allocation\n");			
		return 1;
	}

	int nbDecks = (nbPlayers+11)/12;

    initPlayers(nbPlayers, nbDecks, players);

	All_card(&all_card);                    // Creates the 19 cards
	Deck(all_card, &deck, nbDecks);					// Creates the deck
	
	srand(time(NULL));
	MixAllCard(deck, nbDecks);                           //Mix Deck
	
	//PrintDeckTest(deck, nbDecks);                    // function print test
	
	game(nbDecks, deck, nbPlayers, players);

	for(int i = 0; i < nbPlayers ; i++){
		free(players[i].hand);
	}
	free(players);
	free(all_card);
	free(deck);
    
    return 0;
}
