#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "player.h"
#include "card.h"

void roundTable(int nbCardsDeck, int* indexDeck, Card* deck, int nbPlayers, Player* player){

    char rep;
    char nextChar;
    int itemsRead;


    // Round of table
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


        // Case where the player stops drawing cards 
        if(rep == 'n' || rep == 'N'){       
            player[j].moveBack = 1;
        }


        // Case where the player draw a card
        else if (rep == 'o' || rep == 'O'){

            int lastCardsPlayer = player[j].nbCards;


            // add a card to the player's hand
            player[j].nbCards++;                        
            player[j].hand[lastCardsPlayer] = deck[*indexDeck].display;
            (*indexDeck)++;


            // display the hand of the player
            printf("\n%s : ", player[j].pseudo);
            for(int card = 0; card < player[j].nbCards ; card++){
                printf("%s ", player[j].hand[card]);     
            }
            printf("\n");
            
            
            // manage duplicates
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


            // Skip the rest if the player has a duplicate card
            if(player[j].moveBack == 1){
                continue;
            }
            
            
            // Verification of flip7
            int countNumberCards = 0;
            
            for(int card = 0; card < player[j].nbCards; card++){
                char* currentCard = player[j].hand[card];

                // Count to know if the player has made a flip7 
                if(currentCard[0] >= '0' && currentCard[0] <= '9'){
                    countNumberCards++;
                }
            }

            
            if(countNumberCards == 7){
                printf("\n*** Flip 7 ! %s a 7 cartes nombres différentes et gagne la manche ! +15 points bonus***\n", player[j].pseudo);

                // Force other players to stop the set to finish the set
                for(int p=0; p < nbPlayers; p++){
                    player[p].moveBack = 1;
                }
                // Finish the round of table
                break;
            }
        }
    }

}



void set(int nbCardsDeck, int nbDecks, int* indexDeck, Card* deck, int nbPlayers, Player* player){

    int not_finish = 1;
    
    // Init the first card of players
    for(int j=0; j<nbPlayers; j++){                 
    
        player[j].hand[0] = deck[*indexDeck].display;        
        player[j].nbCards = 1;                      
        (*indexDeck)++;

        printf("%s : %s\n", player[j].pseudo, player[j].hand[0]);

    }

    // Start of set
    while(not_finish){

        roundTable(nbCardsDeck, indexDeck, deck, nbPlayers, player);

        // Out of cards
        if(*indexDeck == nbCardsDeck){
            printf("\nPlus de cartes !\n");
            break;
        }

        // As long as at least one person is already playing, the set continue
        not_finish = 0;
        for(int p = 0 ; p < nbPlayers ; p++){
            if(player[p].moveBack == 0){
                not_finish = 1;                             
                break;
            }
        }
        
    }
    // End of set
    
    // Score calculation & adding the set score to the game score
    printf("\n--- Résultats de la manche ---\n");

    // Browse players
    for(int p=0; p < nbPlayers ; p++){

        int sumNumbers = 0;
        int sumBonus = 0;
        int multiplier = 1;
        int countNumberCards = 0;

        // Browse the current player's hand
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

        // Reset for the next set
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

    int nbCardsDeck = nbDecks * 85;
    int not_finish = 1;
    int indexDeck = 0;
    int nbSet = 1;

    // Start of the game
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
    // End of the game

    printf("\n=============== Fin de la partie ================\n");

    

}