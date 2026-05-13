#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "player.h"
#include "display.h" // displayHeader()
#include "rules.h"   // askOorN()


// Ask the number of players for the game and return it
int askNumberPlayers(){
    
    // declaration of variables
    int N = -1;
    int itemsRead = 0;
    char nextChar;
    int error = 0;
    
    // loop
    do{
        
        displayHeader();
        if(error == 1){
            printf(" Erreur de saisie (entrez uniquement un nombre entier >= 2).\n");   
        }
        printf(" Saisir le nombre de joueur : ");
        error = 0;

        nextChar = '\0'; // To avoid infinity loop
    
        itemsRead = scanf("%d%c", &N, &nextChar);

        if(itemsRead == 2 && nextChar == '\n' && N >= 2){
            break;
        }
        

        if(itemsRead != 2 || nextChar != '\n'){
            while(getchar() != '\n');       // Empty the buffer
        }
        
        error = 1;

    } while(1);

    printf("\n");

    return N;
}

char askCardPlayer(const char* username){

    char rep;
    char nextChar;
    int itemsRead;
    
    printf("\n %s, voulez-vous retirer une carte ? [O/n] : ", username);
    
    do{                       
        nextChar = '\0'; // For avoid infinity loop
        
        itemsRead = scanf("%c%c", &rep, &nextChar);
        
        if(itemsRead == 2 && (rep == 'o' || rep == 'O' || rep == 'n' || rep == 'N') && nextChar == '\n'){
            break;
        }
        
        if(itemsRead != 2 || nextChar != '\n'){
            while(getchar() != '\n');
        }
        
        printf(" Mauvaise saisie. Réessayez : "); 

        } while(1);


        return rep;
}

int askMainMenu(){

    int choice = 0;
    int itemsRead;
    char nextChar;

    do {
        printf("\n Que voulez-vous faire ? (1-3) : ");

        nextChar = '\0'; // For avoid infinity loop
        
        itemsRead = scanf("%d%c", &choice, &nextChar);

        if (itemsRead == 2 && nextChar == '\n' && choice >= 1 && choice <= 3) {
            break;
        }

        if (itemsRead != 2 || nextChar != '\n') {
            while(getchar() != '\n');
        }

        printf(" Saisie invalide. Veuillez entrer 1, 2 ou 3.\n");

    } while(1);

    return choice;
}


// init players. Arguments : int nbPlayers, Player* tab. Return : tab by ptr 
void initPlayers(int nbPlayers, int nbDecks, Player* tab){

    int itemsRead;
    char nextChar;
    int isDuplicate;
    int tooLong;

    for(int i=0; i<nbPlayers; i++){

        itemsRead = 0;
        
        do{
            isDuplicate = 0;
            tooLong = 0;
            
            printf(" Saisir le pseudo du joueur %d : ",i+1);

            nextChar = '\0';
            
            itemsRead = scanf("%49s%c", tab[i].username, &nextChar);

            if(itemsRead == 2 && nextChar == '\n'){

                if(strlen(tab[i].username) > 10){
                    tab[i].username[10] = '.';
                    tab[i].username[11] = '\0';
                    tooLong = 1;
                }

                for(int j = 0 ; j < i ; j++){
                    if(strcmp(tab[i].username, tab[j].username) == 0){
                        isDuplicate = 1;
                        break;
                    }
                }

                if(isDuplicate == 1){
                    printf(" Ce pseudo est déjà pris ! Veuillez en choisir un autre.\n");
                    continue;
                }
                else{
                    if(tooLong == 1){
                        printf(" Votre pseudo est long, il sera afficher comme cela : %s\n\n Voulez-vous changer ? [O/n] : ", tab[i].username);
                        int rep = askOorN();
                        if(rep == 1){
                            continue;
                        }
                    }
                    break;
                }
            }


            if(itemsRead != 2 || nextChar != '\n'){
                while(getchar() != '\n');       // Empty the buffer
            }

            printf(" Erreur de saisie (entrer un pseudo sans espace).\n");
       
        } while(1);
        
        // init the game score
        tab[i].gameScore = 0;   

        // init the set score
        tab[i].setScore = 0;   

        // init the hand
        int maxCards = MAX_CARDS(nbDecks);

        tab[i].hand = malloc(maxCards * sizeof(Card*));
        if (tab[i].hand == NULL) {
            printf(" Erreur critique : Plus de RAM disponible pour le joueur %d.\n\n", i);
            exit(1);
        }

        for(int j = 0; j < maxCards ; j++){
            tab[i].hand[j] = NULL;                      
        }
        
        // init the number of cards
        tab[i].nbCards = 0;  

        // init the hasFinishedSet
        tab[i].hasFinishedSet = 0;                          
        
    }
}
