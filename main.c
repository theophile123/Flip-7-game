#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "player.h"
#include "card.h"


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
	if(initAllCard(&all_card) == -1 || createDeck(all_card, &deck, nbDecks) == -1){
		printf("Erreur critique : allocation des cartes impossible. Arrêt du jeu.\n");

		// free all allocations
		for(int i = 0; i < nbPlayers ; i++) {
            if(players[i].hand != NULL){
				 free(players[i].hand);
			}
        }
        free(players);
        if(all_card != NULL){
			free(all_card);
		}
        if(deck != NULL){
			free(deck);
		} 
        
        return EXIT_FAILURE;
	}					
	
	srand(time(NULL));
	Shuffle(deck, nbDecks);                           //Mix Deck
	game(nbDecks, deck, nbPlayers, players);
	//PrintDeckTest(deck, nbDecks);                    // function print test
	


	// free allocations
	for(int i = 0; i < nbPlayers ; i++){
		free(players[i].hand);
	}
	free(players);
	free(all_card);
	free(deck);
    
    return 0;
}
