#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <card.h>


void MixAllCard(Card *deck){
      srand(time(NULL));
      
      for(int i = 84; i > 0; i--){
         int j = rand() % (i + 1); // swap
         Card tmp = deck[i];
         deck[i] = deck[j];
         deck[j] = tmp;
     }
}     
