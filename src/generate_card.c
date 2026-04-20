#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "card.h"
#define SIZE_CARD 19

int All_card(Card** all_card){                           //She creates the 19 cards in the tab

    *all_card = malloc(sizeof(Card)*SIZE_CARD); 
    if ((*all_card) == NULL){
        printf("Error\n");
        return -1;                                       // error  --> DO LATER
    }

    for (int i = 0; i < 13; i ++){                      // 13 because 13 is number of basic cards
       (*all_card)[i].value = i;
       sprintf((*all_card)[i].display, "%d", i);        // convert int in char
    }

    (*all_card)[13].value = 20;                        // = x2 , define later ; number 13 == "x2"
    strcpy((*all_card)[13].display, "x2");


    for (int i = 14; i < 19; i ++){                  // 14 to 19 specialize cards
       (*all_card)[i].value = (i - 13) * 2;          // +2, +4, ... , +10
       (*all_card)[i].display[0] =  '+';
        sprintf(&(*all_card)[i].display[1], "%d", (*all_card)[i].value);     // convert int in char
    }

    return 0;
}

int Deck(Card all_card[], Card** deck, int nbDeck){              //creates one deck of size 85 cards with all types of cards
    int sommme_nbe, i;
    (*deck) = malloc(sizeof(Card)*85*nbDeck);
    if ((*deck) == NULL){
        printf("Error\n");
        return -1;                                  // error  --> DO LATER
    }
    (*deck)[0] = all_card[0];
                                                    // fill the array with basics cards
    for(i = 1; i <= 12; i++){
        sommme_nbe = (i*(i + 1))/2 - i;             // formula : n(n+1) / 2 - n = 1 + 2 + 3 + ... + 12 - 12;
        for(int y = 1; y <= i; y ++){
            (*deck)[sommme_nbe + y] = all_card[i];
        }
    }

                                                    // fill the array with specializes cards
    for (int b = (sommme_nbe + i); b < (sommme_nbe + i + 6); b ++){
        (*deck)[b] = all_card[b - sommme_nbe - i + 13];
    }
    return 0;
}

void PrintDeckTest(Card *deck){
    printf("PRINT OF DECK \n \n");
	for (int i = 0; i < 85; i ++){
		printf("(Card [%s] ) : ", deck[i].display);
		printf("value %d\n", deck[i].value);
	}
}


