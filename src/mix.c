#include<stdio.h>
#include<stdlib.h>

#include "card.h"



void MixAllCard(Card *deck, int nbDeck){
      

    int totalCards = nbDeck * 85;  

    for( int i = totalCards-1 ; i > 0 ; i--){
            
        // new index
        int j = rand() % (i+1);        
            
        // swap
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }

}   

