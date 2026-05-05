#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card.h"

// create the SIZE_UNIQUE_CARDS different cards
Card* initAllCard(){                           

    // allocation
    Card* all_card = malloc(sizeof(Card) * SIZE_UNIQUE_CARDS);  

    // management error --> DO LATER
    if (all_card == NULL){
        printf("Error\n");
        return NULL;                                    
    }

    // Creation of the SIZE_NUMBER_CARDS basic cards
    for (int i = 0; i < SIZE_NUMBER_CARDS; i++){                      
       all_card[i].value = i;
       sprintf(all_card[i].display, "%2d", i);        // int -> char
       all_card[i].type = 0;
    }

    // Creation of the "x2" card, define later ; number "SIZE_NUMBER_CARDS" == "x2"
    all_card[SIZE_NUMBER_CARDS].value = 20;                        
    strcpy(all_card[SIZE_NUMBER_CARDS].display, "x2");
    all_card[SIZE_NUMBER_CARDS].type = 2;


    // Creation of the special cards (SIZE_NUMBER_CARDS+1 to SIZE_UNIQUE_CARDS)
    for (int i = SIZE_NUMBER_CARDS + 1; i < SIZE_UNIQUE_CARDS; i++){                  
       all_card[i].value = (i - SIZE_NUMBER_CARDS) * 2;          // +2, +4, ... , +10
       all_card[i].display[0] =  '+';
        sprintf(&all_card[i].display[1], "%d", all_card[i].value);     // int -> char
        all_card[i].type = 1;
    }

    return all_card;
}

// create a deck of (nbDeck*SIZE_DECK_BASE) cards
Card* createDeck(const Card* all_card, int nbDeck){

    // allocation 
    Card* deck = NULL;
    deck = malloc(sizeof(Card) * SIZE_DECK_BASE * nbDeck);
    
    // error management --> DO LATER
    if (deck == NULL){
        printf("Error\n");
        return NULL; 
    }

    int index = 0;

    // loop of numbers deck
    for(int d = 0; d < nbDeck; d++){

        // card 0
        deck[index] = all_card[0];
        index++;

        // Cards 1 to 12
        for(int i = 1 ; i < SIZE_NUMBER_CARDS ; i++){
            for(int y = 0; y < i; y++){
                deck[index] = all_card[i];
                index++;
            }
        }

        // Special cards
        for (int b = SIZE_NUMBER_CARDS ; b < SIZE_UNIQUE_CARDS; b++){
            deck[index] = all_card[b];
            index++;
        }
    }

    return deck;
}

void Shuffle(Card *deck, int nbDeck){
      

    int totalCards = nbDeck * SIZE_DECK_BASE;  

    for( int i = totalCards-1 ; i > 0 ; i--){
            
        // new index
        int j = rand() % (i+1);        
            
        // swap
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }

}

int partition(StatPair* array, int start, int end){
    float pivot = array[start].prob;
    int inf = start + 1;
    StatPair temp;
    for(int i = inf ; i <= end ; i++){
        if(array[i].prob >= pivot){
            temp = array[i];
            array[i] = array[inf];
            array[inf] = temp;
            inf++;
        }
    }
    temp = array[start];
    array[start] = array[inf - 1];
    array[inf - 1] = temp;

    return inf - 1;
}

void quickSort(StatPair* array, int start, int end){
    if(start < end){
        int pivot = partition(array, start, end);
        quickSort(array, start, pivot-1);
        quickSort(array, pivot+1, end);
    }
}

float* probabilities(const Card* AllCards, const Card* deck, const int* indexDeck, int nbCardsDeck, const int* remainingCards){

	float* stats = NULL;
	
	float cpt;
	
	stats = malloc(SIZE_UNIQUE_CARDS * sizeof(float));
	
	if(stats == NULL){
		return NULL;
	}
	
	for(int j = 0 ; j < SIZE_UNIQUE_CARDS ; j++){
		cpt = 0;
		for(int i = *indexDeck ; i < nbCardsDeck ; i++){
			if(strcmp(AllCards[j].display, deck[i].display) == 0){
				cpt++;
			}
		}
		stats[j] = (cpt / (*remainingCards)) * 100.0;
	}

	
	return stats;

}

void PrintDeckTest(const Card *deck, int nbDeck){
    
    printf("PRINT OF DECK \n \n");

    int maxCard = nbDeck * SIZE_DECK_BASE;
	
    for (int i = 0; i < maxCard; i++){
		printf("(Card [%s]) : ", deck[i].display);
		printf("value %d ; type %d\n", deck[i].value, deck[i].type);
	}
}


