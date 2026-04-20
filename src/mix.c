#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include "card.h"



void MixAllCard(Card *deck, int nbDeck){
      

      
      
    for(int i = 84; i > 0; i--){

        int i = nbDeck * 84;  

        for( i=i ; i > 0; i--){
            
            // new index
            int j = rand() % (i + 1); 
            
            // swap
            Card tmp = deck[i];
            deck[i] = deck[j];
            deck[j] = tmp;
        }
    }
}   

