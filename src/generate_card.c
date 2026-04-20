#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "card.h"
#define SIZE_CARD 19

// create the 19 different cards
int All_card(Card** all_card){                           

    // allocation
    *all_card = malloc(sizeof(Card)*SIZE_CARD); 

    // management error --> DO LATER
    if ((*all_card) == NULL){
        printf("Error\n");
        return -1;                                    
    }

    // Creation of the 13 basic cards
    for (int i = 0; i < 13; i ++){                      
       (*all_card)[i].value = i;
       sprintf((*all_card)[i].display, "%d", i);        // int -> char
    }

    // Creation of the "x2" card, define later ; number 13 == "x2"
    (*all_card)[13].value = 20;                        
    strcpy((*all_card)[13].display, "x2");


    // Creation of the special cards (14 to 19)
    for (int i = 14; i < 19; i ++){                  
       (*all_card)[i].value = (i - 13) * 2;          // +2, +4, ... , +10
       (*all_card)[i].display[0] =  '+';
        sprintf(&(*all_card)[i].display[1], "%d", (*all_card)[i].value);     // int <-> char
    }

    return 0;
}

// create a deck of (nbDeck*85) cards
int Deck(Card all_card[], Card** deck, int nbDeck){

    // allocation 
    (*deck) = malloc(sizeof(Card) * 85 * nbDeck);
    
    // error management --> DO LATER
    if (*deck == NULL){
        printf("Error\n");
        return -1; 
    }

    int index = 0;

    // loop of numbers deck
    for(int d = 0; d < nbDeck; d++){

        // card 0
        (*deck)[index] = all_card[0];
        index++;

        // Cards 1 to 12
        for(int i = 1; i <= 12; i++){
            for(int y = 0; y < i; y++){
                (*deck)[index] = all_card[i];
                index++;
            }
        }

        // Special cards
        for (int b = 13; b < 19; b++){
            (*deck)[index] = all_card[b];
            index++;
        }
    }

    return 0;
}

void PrintDeckTest(Card *deck, int nbDeck){
    
    printf("PRINT OF DECK \n \n");

    int maxCard = nbDeck * 85;
	
    for (int i = 0; i < maxCard; i++){
		printf("(Card [%s] ) : ", deck[i].display);
		printf("value %d\n", deck[i].value);
	}
}


