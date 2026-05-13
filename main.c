#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "player.h"
#include "card.h"
#include "data.h"
#include "display.h"

int main(){

	// adjust the size of the terminal
	printf("\033[8;40;89t");

	int gameIsRunning = 1;

	while(gameIsRunning){

		displayMenu();
		
		int choice = askMainMenu();

		switch(choice){

			// Play game
			case 1: {
				Card* all_card = NULL;                      // array SIZE_UNIQUE_CARDS types cards
				Card* deck = NULL;                         // array deck
				Player* players = NULL;
			
				int nbPlayers = askNumberPlayers();
				
				players = malloc(sizeof(Player) * nbPlayers);
			
				// How to manage that?
				if(players == NULL){
					printf(" Erreur critique : allocation des joueurs impossible.\n");			
					return 1;
				}
			
				int nbDecks = (nbPlayers+11)/12;
			
				initPlayers(nbPlayers, nbDecks, players);
			
				
				// Creates the SIZE_UNIQUE_CARDS cards
				all_card = initAllCard();
				if(all_card == NULL){
					printf(" Erreur critique : allocation des cartes uniques impossible.\n");
					for(int i = 0; i < nbPlayers ; i++) {
						if(players[i].hand != NULL){
							free(players[i].hand);
						} 
					}
					free(players);
					return 1;
				}
				
				// Creates the deck
				deck = createDeck(all_card, nbDecks);
				if(deck == NULL){
					printf(" Erreur critique : allocation du paquet impossible.\n");
					for(int i = 0; i < nbPlayers ; i++) {
						if(players[i].hand != NULL){
							free(players[i].hand);
						} 
					}
					free(players);
					free(all_card); 
					return 1;
				}
			
				srand(time(NULL));
				Shuffle(deck, nbDecks);						// Mix Deck
				game(nbDecks, deck, nbPlayers, players, all_card);	// Run game			
			
				// free allocations
				for(int i = 0; i < nbPlayers ; i++){
					free(players[i].hand);
				}
				free(players);
				free(all_card);
				free(deck);
				
		
				printf("\n Appuyez sur [Entrée] pour retourner au menu principal...");
				while(getchar() != '\n');
		
				break;
			}

			// display rules
			case 2: {
				displayRules();
				break;
			}

			// Quit game
			case 3: {
				gameIsRunning = 0;
				break;
			}
		}

	}

	CLEAR_SCREEN();
	printf("\n Merci d'avoir joué à FlipTech !\n\n");
    
    return 0;
}
