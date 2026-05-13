#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "player.h"
#include "card.h"
#include "rules.h"
#include "display.h"
#include "data.h"

void roundTable(int* remainingCards, int* indexDeck, Card* deck, int nbPlayers, Player* player, const Card* all_card, int nbCardsDeck, int nbSet){

    char rep;


    // Round of table
    for(int j=0; j<nbPlayers; j++){

        // if the deck is empty, the set stop
        if(*remainingCards == 0){
            break;                          
        }

            
        // if the player stopped to draw, he stop to play during the whole set
        if(player[j].hasFinishedSet == 1){
            continue;                      
        }

        const Player* currentWinner = winner(player, nbPlayers);

        displayHeaderInGame(nbSet,*remainingCards);
        displayPlayersStatus(nbPlayers, player, currentWinner);
        displayPlayerHand(&player[j]);

        float* stats = probabilities(all_card, deck, indexDeck, nbCardsDeck, remainingCards);

        if(stats != NULL){
            displayStats(stats, all_card);

            free(stats);
        }


        // ask if the player want to draw a card or not
        rep = askCardPlayer(player[j].username);


        // Case where the player stops drawing cards 
        if(rep == 'n' || rep == 'N'){       
            player[j].hasFinishedSet = 1;
        }


        // Case where the player draw a card
        else if (rep == 'o' || rep == 'O'){

            int lastCardsPlayer = player[j].nbCards;

            const Card* drawnCard = &deck[*indexDeck];


            // add a card to the player's hand
            player[j].nbCards++;                        
            player[j].hand[lastCardsPlayer] = &deck[*indexDeck];
            (*remainingCards)--;
            (*indexDeck)++;


            currentWinner = winner(player, nbPlayers);

            displayHeaderInGame(nbSet, *remainingCards);
            displayPlayersStatus(nbPlayers, player, currentWinner);

            displayPlayerHand(&player[j]);

            printf(" 🃏 %s vient de piocher : [ %3s ]\n", player[j].username, drawnCard->display);
            
            // manage duplicates
            for(int card = 0; card<lastCardsPlayer; card++){
                if(strcmp(player[j].hand[card]->display, player[j].hand[lastCardsPlayer]->display) == 0){
                    // Make sure is a card number and not a bonus
                    if(player[j].hand[card]->type == 0){
                        printf(BOLD"\n 💥 Cartes nombre en double ! %s quitte la manche...\n"RESET, player[j].username);                                     
                        player[j].hasFinishedSet = 1;                                     
                        player[j].nbCards = 0;
                        break;
                    }
                }
            }

            
            
            if(player[j].hasFinishedSet == 0){
                // Verification of flip7
                if(checkFlip7(&player[j]) == 1){
                    printf(BOLD"\n 🎰 Flip 7 ! %s a 7 cartes nombres différentes et gagne la manche ! +15 points bonus \n"RESET, player[j].username);
                    
                    // Force other players to stop the set to finish the set
                    for(int p=0; p < nbPlayers; p++){
                        player[p].hasFinishedSet = 1;
                    }
                }
            }

            printf(" \nAppuyez sur [Entrée] pour passer la main...");
            while(getchar() != '\n');
            
            // Skip the rest if the player has a duplicate card
            if(player[j].hasFinishedSet == 1){
                continue;
            }
            
            if(checkFlip7(&player[j]) == 1){
                break;
            }
        }
    }

}



void set(int* remainingCards, int nbDecks, int* indexDeck, Card* deck, int nbPlayers, Player* player, const Card* all_card, int nbCardsDeck, int nbSet){

    int not_finish = 1;

    
    // Init the first card of players
    for(int j=0; j<nbPlayers; j++){
        
        if(*remainingCards == 0){
            break;
        }
    
        player[j].hand[0] = &deck[*indexDeck];        
        player[j].nbCards = 1;                      
        (*indexDeck)++;
        (*remainingCards)--;

    }

    // Start of set
    while(not_finish){

        roundTable(remainingCards, indexDeck, deck, nbPlayers, player, all_card, nbCardsDeck, nbSet);

        // Out of cards
        if(*remainingCards == 0){
            printf("\nPlus de cartes !\n");
            break;
        }

        // As long as at least one person is already playing, the set continue
        not_finish = 0;
        for(int p = 0 ; p < nbPlayers ; p++){
            if(player[p].hasFinishedSet == 0){
                not_finish = 1;                             
                break;
            }
        }
        
    }
    // End of set
    
    // Score calculation & adding the set score to the game score
    for(int p=0; p < nbPlayers ; p++){

        player[p].setScore = scoreCalculation(&player[p]);

        // Adding to the global score
        player[p].gameScore += player[p].setScore;

        // Reset for the next set
        player[p]. setScore = 0;                   
        player[p].nbCards = 0;                            
        player[p].hasFinishedSet = 0;                            
                                   
        for(int j=0; j < MAX_CARDS(nbDecks); j++){
            player[p].hand[j] = NULL;                       
        }

    }
    
}



void game(int nbDecks, Card* deck, int nbPlayers, Player* player, const Card* all_card){

    int nbCardsDeck = nbDecks * SIZE_DECK_BASE;
    int indexDeck = 0;
    int remainingCards = nbCardsDeck - indexDeck;
    int not_finish = 1;
    int nbSet = 1;

    // Start of the game
    while(not_finish){
        set(&remainingCards, nbDecks, &indexDeck, deck, nbPlayers, player, all_card, nbCardsDeck, nbSet);
        nbSet++;

        if(remainingCards == 0){
            not_finish = 0;
            break;
        }

        for(int p = 0; p < nbPlayers ; p++){

            if(player[p].gameScore >= 200){

                if(tie(player, nbPlayers) == 1){
                    printf("Egalité parfaite pour la première place ! Nouvelle manche pour départager !\n");
                    break;
                }

                else{
                    not_finish = 0;
                    break;
                }
            }
        }
    }
    // End of the game

    printf("\n=============== Fin de la partie ================\n");

    if(tie(player, nbPlayers) == 1) {
        printf("\nMATCH NUL ! Le paquet est vide et les meilleurs joueurs sont a égalité !\n");
    } 
    else {

        const Player* winnerGame = winner(player, nbPlayers);
        displayWinner(winnerGame);
    }
    

    // affiche score fin de partie
    displayEndGame(player, nbPlayers);




    int itemsRead;
    char save;
    char nextChar;

    do{
        printf("\nSouhaitez vous enregistrer les scores de la partie ? [O/n] : ");

        nextChar = '\0';

        itemsRead = scanf("%c%c", &save, &nextChar);

        if(itemsRead == 2 && (save == 'o' || save == 'O' || save == 'n' || save == 'N') && nextChar == '\n'){
            break;
        }

        if(itemsRead != 2 || nextChar != '\n'){
            while(getchar() != '\n');
        }

        printf("Mauvaise saisie. Réesayez : \n");

    } while(1);

    if (save == 'o' || save == 'O'){
        fill_file(player, nbPlayers);
    }
    

}
