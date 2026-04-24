#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "player.h"
#include "card.h"
#include "data.h"

int main(){

	Card* all_card = NULL;                      // array SIZE_UNIQUE_CARDS types cards
	Card* deck = NULL;                         // array deck
	Player* players = NULL;

    int nbPlayers = askNumberPlayers();
    
    players = malloc(sizeof(Player) * nbPlayers);

	// How to manage that?
	if(players == NULL){
		printf("Erreur critique : allocation des joueurs impossible.\n");			
		return EXIT_FAILURE;
	}

	int nbDecks = (nbPlayers+11)/12;

    initPlayers(nbPlayers, nbDecks, players);

	
	// Creates the SIZE_UNIQUE_CARDS cards
	all_card = initAllCard();
    if(all_card == NULL){
		printf("Erreur critique : allocation des cartes uniques impossible.\n");
        for(int i = 0; i < nbPlayers ; i++) {
			if(players[i].hand != NULL){
				free(players[i].hand);
			} 
        }
        free(players);
        return EXIT_FAILURE;
    }
	
	// Creates the deck
	deck = createDeck(all_card, nbDecks);
	if(deck == NULL){
        printf("Erreur critique : allocation du paquet impossible.\n");
        for(int i = 0; i < nbPlayers ; i++) {
            if(players[i].hand != NULL){
				free(players[i].hand);
			} 
        }
        free(players);
        free(all_card); 
        return EXIT_FAILURE;
    }

	srand(time(NULL));
	Shuffle(deck, nbDecks);                           //Mix Deck
	game(nbDecks, deck, nbPlayers, players);
	//PrintDeckTest(deck, nbDecks);                    // function print test
	fill_file(players, nbPlayers);                     // function to save data of game

	// free allocations
	for(int i = 0; i < nbPlayers ; i++){
		free(players[i].hand);
	}
	free(players);
	free(all_card);
	free(deck);
    
    return 0;
}
