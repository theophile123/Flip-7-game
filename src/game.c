#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "player.h"
#include "card.h"
#include "rules.h"
#include "display.h"
#include "data.h"

void roundTable(int* remainingCards, int* indexDeck, Card* deck, int nbPlayers, Player* player, const Card* all_card, int nbCardsDeck, int nbSet){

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

        displayHeaderInGame(nbSet,*remainingCards);
        displayPlayersStatus(nbPlayers, player);
        int score = scoreCalculation(&player[j]);
        displayPlayerHand(&player[j], score);

        float* stats = probabilities(all_card, deck, indexDeck, nbCardsDeck, remainingCards);

        if(stats != NULL){
            displayStats(stats, all_card);

            free(stats);
        }


        // ask if the player want to draw a card or not
        printf("\n %s, voulez-vous retirer une carte ? [O/n] : ", player[j].username);


        // Case where the player stops drawing cards 
        if(askOorN() == 0){       
            player[j].hasFinishedSet = 1;
        }


        // Case where the player draw a card
        else{

            int lastCardsPlayer = player[j].nbCards;

            const Card* drawnCard = &deck[*indexDeck];


            // add a card to the player's hand
            player[j].nbCards++;                        
            player[j].hand[lastCardsPlayer] = &deck[*indexDeck];
            (*remainingCards)--;
            (*indexDeck)++;
            
            // manage duplicates
            for(int card = 0; card<lastCardsPlayer; card++){
                if(strcmp(player[j].hand[card]->display, player[j].hand[lastCardsPlayer]->display) == 0){
                    // Make sure is a card number and not a bonus
                    if(player[j].hand[card]->type == 0){
                        
                        int tempNbCards = player[j].nbCards;
    
                        // To display "Elimine"
                        player[j].hasFinishedSet = 1;                                     
                        player[j].nbCards = 0;
    
                        displayHeaderInGame(nbSet, *remainingCards);
                        displayPlayersStatus(nbPlayers, player);
    
                        // To display the hand 
                        player[j].nbCards = tempNbCards;
                        score = scoreCalculation(&player[j]);
                        displayPlayerHand(&player[j], score);
    
                        // To empty the hand definitively
                        player[j].nbCards = 0;
                        
                        printf(" 🃏 %s vient de piocher : [ %3s ]\n", player[j].username, drawnCard->display);
                        printf(BOLD"\n 💥 Cartes nombre en double ! %s quitte la manche...\n"RESET, player[j].username);
                        
                        printf("\n Appuyez sur [Entrée] pour passer la main...");
                        while(getchar() != '\n');

                        break;
                    }
                }
            }

            
            
            if(player[j].hasFinishedSet == 0){
                // Verification of flip7
                if(checkFlip7(&player[j]) == 1){
                    
                    // Force other players to stop the set to finish the set
                    for(int p=0; p < nbPlayers; p++){
                        player[p].hasFinishedSet = 1;
                    }
                    
                    displayHeaderInGame(nbSet, *remainingCards);
                    displayPlayersStatus(nbPlayers, player);
                    score = scoreCalculation(&player[j]);
                    displayPlayerHand(&player[j], score);
                    
                    printf(" 🃏 %s vient de piocher : [ %3s ]\n", player[j].username, drawnCard->display);
                    printf(BOLD"\n 🎰 Flip 7 ! %s a 7 cartes nombres différentes et gagne la manche ! +15 points bonus \n"RESET, player[j].username);

                    printf("\n Appuyez sur [Entrée] pour passer à la manche suivante...");
                    while(getchar() != '\n');

                    break;
                
                }
                // if there is no double card or flip7
                else{
                    displayHeaderInGame(nbSet, *remainingCards);
                    displayPlayersStatus(nbPlayers, player);
                    score = scoreCalculation(&player[j]);
                    displayPlayerHand(&player[j], score);
    
                    printf(" 🃏 %s vient de piocher : [ %3s ]\n", player[j].username, drawnCard->display);
                    
                    printf("\n Appuyez sur [Entrée] pour passer la main...");
                    while(getchar() != '\n');
                }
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

    if(*remainingCards == 0){
        displayHeaderInGame(nbSet, *remainingCards);
        displayPlayersStatus(nbPlayers, player);
        
        printf(BOLD RED "\n 🛑 La pioche s'est vidée pendant la distribution initiale !\n" RESET);
        printf("\n Appuyez sur [Entrée] pour afficher le classement final...");
        while(getchar() != '\n');
        
        not_finish = 0;
    }

    // Start of set
    while(not_finish){

        roundTable(remainingCards, indexDeck, deck, nbPlayers, player, all_card, nbCardsDeck, nbSet);

        // Out of cards
        if(*remainingCards == 0){
            printf(BOLD RED "\n 🛑 Plus de cartes dans la pioche ! Fin de la partie.\n" RESET);
            printf("\n Appuyez sur [Entrée] pour afficher le classement final...");
            while(getchar() != '\n');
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

        // Adding set score to game score
        player[p].gameScore += scoreCalculation(&player[p]);

        // Reset for the next set                  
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
            break;
        }

        for(int p = 0; p < nbPlayers ; p++){

            if(player[p].gameScore >= 200){

                if(tie(player, nbPlayers) == 1){
                    displayHeaderInGame(nbSet, remainingCards);
                    displayPlayersStatus(nbPlayers, player);
                    printf(BOLD RED "\n ⚔️  ÉGALITÉ ! Une manche supplémentaire est lancée pour vous départager ! ⚔️\n" RESET);
                    printf(" Appuyez sur [Entrée] pour commencer une manche supplémentaire...");
                    while(getchar() != '\n');                    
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
    

    // affiche score fin de partie
    displayEndGame(player, nbPlayers);

    printf("\n Souhaitez vous enregistrer les scores de la partie ? [O/n] : ");

    if (askOorN() == 1){
        fill_file(player, nbPlayers);
    }
    

}
