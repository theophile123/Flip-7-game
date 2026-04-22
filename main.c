#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "player.h"
#include "card.h"


int main(){

	Card* all_card = NULL;                      // array SIZE_UNIQUE_CARDS types cards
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

	initAllCard(&all_card);                    // Creates the SIZE_UNIQUE_CARDS cards
	createDeck(all_card, &deck, nbDecks);					// Creates the deck
	
	srand(time(NULL));
	Shuffle(deck, nbDecks);                           //Mix Deck
	
	//PrintDeckTest(deck, nbDecks);                    // function print test
	
	game(nbDecks, deck, nbPlayers, players);


	// free allocations
	for(int i = 0; i < nbPlayers ; i++){
		free(players[i].hand);
	}
	free(players);
	free(all_card);
	free(deck);
    
    return 0;
}
