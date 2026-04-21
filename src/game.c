#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "player.h"
#include "card.h"

void roundTable(int nbCardsDeck, int* indexDeck, Card* deck, int nbPlayers, Player* player){

    // declaration of variables
    char rep;
    char nextChar;
    int itemsRead;


    // round of table
    for(int j=0; j<nbPlayers; j++){

        // if the deck is empty, the set stop
        if(*indexDeck == nbCardsDeck){
            break;                          
        }
            
        // if the player stopped to draw, he stop to play during the whole set
        if(player[j].moveBack == 1){
            continue;                      
        }

        // ask if the player want to draw a card or not
        do{                                                                        
            printf("\n%s, voulez-vous retirer une carte ? [O/n] : ", player[j].pseudo);

            itemsRead = scanf("%c%c", &rep, &nextChar);

            if(itemsRead == 2 && (rep == 'o' || rep == 'O' || rep == 'n' || rep == 'N') && nextChar == '\n'){
                break;
            }

            if(nextChar != '\n'){
                while(getchar() != '\n');
            }

            printf("Mauvaise saisie. Réessayez :\n");

        } while(1);



        if(rep == 'n' || rep == 'N'){       // if the player stop to draw, he stop to play the next round of table for the whole set
            player[j].moveBack = 1;
        }

        else if (rep == 'o' || rep == 'O'){

            int lastCardsPlayer = player[j].nbCards;

            // updated the number of cards of the player
            player[j].nbCards++;                        

            player[j].hand[lastCardsPlayer] = deck[*indexDeck].display;
            (*indexDeck)++;

            // display the hand of the player
            printf("\n%s : ", player[j].pseudo);
            for(int card = 0; card < player[j].nbCards ; card++){
                printf("%s ", player[j].hand[card]);     
            }
            printf("\n");
            
            
            
            // if the card that the player just draw is already in his hand, he lose his score and stop to play the set
            for(int card = 0; card<lastCardsPlayer; card++){
                if(strcmp(player[j].hand[card], player[j].hand[lastCardsPlayer]) == 0){
                    // Make sure is a card number and not a bonus
                    if(player[j].hand[card][0] >= '0' && player[j].hand[card][0] <= '9'){
                        printf("Cartes nombre en double ! %s quitte la manche...\n", player[j].pseudo);                                     
                        player[j].moveBack = 1;                                     
                        player[j].nbCards = 0;
                        break;
                    }
                }
            }

            if(player[j].moveBack == 1){
                continue;
            }
            
            
            int countNumberCards = 0;
            
            // browse the hand player
            for(int card = 0; card < player[j].nbCards; card++){
                char* currentCard = player[j].hand[card];

                // count to know if the player has made a flip7 
                if(currentCard[0] >= '0' && currentCard[0] <= '9'){
                    countNumberCards++;
                }
            }

            // Verification of flip7
            if(countNumberCards == 7){
                printf("\n*** Flip 7 ! %s a 7 cartes nombres différentes et gagne la manche ! +15 points bonus***\n", player[j].pseudo);

                //force other players to stop the set to finish the set
                for(int p=0; p < nbPlayers; p++){
                    player[p].moveBack = 1;
                }
                //finish the round of table
                break;
            }
        }
    }

}

void set(int nbCardsDeck, int nbDecks, int* indexDeck, Card* deck, int nbPlayers, Player* player){

    // declaration of the variables
    int not_finish = 1;
    
    // init the hand of players
    for(int j=0; j<nbPlayers; j++){                 
    
        player[j].hand[0] = deck[*indexDeck].display;        // the "nbPlayers" first cards are hand out to the players
        player[j].nbCards = 1;                      // change the number of cards to 1
        (*indexDeck)++;

        printf("%s : %s\n", player[j].pseudo, player[j].hand[0]);

    }

    // loop of sets
    while(not_finish){

        roundTable(nbCardsDeck, indexDeck, deck, nbPlayers, player);

        if(*indexDeck == nbCardsDeck){
            printf("\nPlus de cartes !\n");
            break;
        }

        not_finish = 0;
        for(int p = 0 ; p < nbPlayers ; p++){
            if(player[p].moveBack == 0){
                not_finish = 1;                             // if at least one person is already playing, the round of table continue
                break;
            }
        }
        
    }
    
    // Score calculation and adding the set score to the game score at the end of the set
    printf("\n--- Résultats de la manche ---\n");

    // browse players
    for(int p=0; p < nbPlayers ; p++){

        // declaration of variables
        int sumNumbers = 0;
        int sumBonus = 0;
        int multiplier = 1;
        int countNumberCards = 0;

        // browse the current player's hand
        for(int c = 0; c < player[p].nbCards; c++){
            char* currentCard = player[p].hand[c];

            if(currentCard[0] >= '0' && currentCard[0] <= '9'){
                sumNumbers += atoi(currentCard); 
                countNumberCards++;
            }
            else if(currentCard[0] == '+'){
                sumBonus += atoi(currentCard); 
            }
            else if(currentCard[0] == 'x'){
                multiplier *= 2; 
            }
        }

        // Final score calculation (before the flip7 bonus) 
        player[p].setScore = (sumNumbers * multiplier) + sumBonus;

        // Flip7 bonus
        if(countNumberCards == 7){
            player[p].setScore += 15;
        }

        // Adding to the global score
        player[p].gameScore += player[p].setScore;
        
        // Display score
        printf("\nScore de %s : %d\n", player[p].pseudo, player[p].gameScore);

        // reset for the next set
        player[p]. setScore = 0;                   
        player[p].nbCards = 0;                            
        player[p].moveBack = 0;                            
                                   
        int nbMaxCardsPlayer = 7 + (6*nbDecks);
        for(int j=0; j<nbMaxCardsPlayer; j++){
            player[p].hand[j] = " ";                       
        }

    }
    
}

void game(int nbDecks, Card* deck, int nbPlayers, Player* player){

    // declarations of variables
    int nbCardsDeck = nbDecks * 85;
    int not_finish = 1;
    int indexDeck = 0;
    int nbSet = 1;

    // loop
    while(not_finish){
        printf("\n=================== Manche %d ===================\n\n",nbSet);
        nbSet++;
        set(nbCardsDeck, nbDecks, &indexDeck, deck, nbPlayers, player);

        if(indexDeck == nbCardsDeck){
            not_finish = 0;
            break;
        }

        for(int p = 0; p < nbPlayers ; p++){
            if(player[p].gameScore >= 200){
                not_finish = 0;
                break;
            }
        }
    }

    printf("\n=============== Fin de la partie ================\n");

    

}