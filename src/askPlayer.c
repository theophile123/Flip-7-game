#include <stdio.h>
#include "player.h"


// Ask the number of players for the game and return it
int askNumberPlayers(){
    
    // declaration of variables
    int N = -1;
    int itemsRead = 0;
    char nextChar;
    
    // loop
    do{
                           
        printf("Saisir le nombre de joueur : ");

    
        itemsRead = scanf("%d%c", &N, &nextChar);

        if(itemsRead == 2 && nextChar == '\n' && N >= 2){
            break;
        }
        

        if(nextChar != '\n'){
            while(getchar() != '\n');       // Empty the buffer
        }
        
        printf("Erreur de saisie (entrez uniquement un nombre entier >= 2).\n");   

    } while(1);

    printf("\n");

    return N;
}


// init players. Arguments : int NbPlayers, Player* tab. Return : tab by ptr 
void initPlayers(int NbPlayers, Player* tab){

    int itemsRead;
    char nextChar;

    for(int i=0; i<NbPlayers; i++){

        itemsRead = 0;

        do{

            printf("Saisir le pseudo du joueur %d : ",i+1); // fill the pseudo
            
            itemsRead = scanf("%49s%c", (tab+i)->pseudo, &nextChar); //

            if(itemsRead == 2 && nextChar == '\n'){
                break;
            }

            if(nextChar != '\n'){
                while(getchar() != '\n');       // Empty the buffer
            }

            printf("Erreur de saisie (entrer un pseudo sans espace).\n");
       
        } while(1);

        printf("%s", (tab+i)->pseudo);

        (tab+i)->gameScore = 0;                             // init the game score

        (tab+i)->setScore = 0;                              // init the set score

        for(int j=0; j<7; j++){
            (tab+i)->hand[j] = ' ';                      // init the hand
        }

        (tab+i)->nbCards = 0;                           // init the number of cards

        (tab+i)->moveBack = 0;                          // init the moveBack
        
    }
}
