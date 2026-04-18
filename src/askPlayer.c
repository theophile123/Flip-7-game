#include <stdio.h>
#include "player.h"


// Ask the number of players for the game and return it
int askNumberPlayers(){
    
    // declaration of variables
    int N = -1;
    int itemsRead = 0;
    
    // loop
    do{
                           
        printf("Saisir le nombre de joueur : ");

    
        itemsRead = scanf("%d", &N);
        
        while(getchar() != '\n');       // Empty the buffer
        
        if(itemsRead != 1 || N < 2){
            printf("Erreur de saisie (entrez un nombre entier >= 2).\n");   
        }

    } while( itemsRead != 1 || N < 2 );

    printf("\n");

    return N;
}


// init players. Arguments : int NbPlayers, Player* tab. Return : tab by ptr 
void initPlayers(int NbPlayers, Player* tab){

    for(int i=0; i<NbPlayers; i++){

        printf("Saisir le pseudo du joueur %d : ",i+1); // fill the pseudo
        scanf("%s", (tab+i)->pseudo );

        (tab+i)->score = 0;                             // init the score

        for(int j=0; j<7; j++){
            (tab+i)->hand[j] = -1;                      // init the hand
        }

        (tab+i)->moveBack = 0;                          // init the moveBack
        
    }
}