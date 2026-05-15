#include <stdio.h>  // printf
#include <string.h> // strcpy

#include "display.h" 
#include "rules.h"  // scoreCalculation & quickSortScore
#include "card.h"   // StatPair & quickSort

// print score and status for all player
void displayPlayersStatus(int nbPlayers, Player* player){
    
    printf("\n 👥 STATUT DES JOUEURS : \n");

    // Live score calculation for all players + max score
    int maxLiveScore = 0;
    for (int p = 0; p < nbPlayers; p++) {
        int liveScore = player[p].gameScore;
        if (player[p].hasFinishedSet == 1 && player[p].nbCards != 0) {
            liveScore += scoreCalculation(&player[p]);
        }
        
        if (liveScore > maxLiveScore) {
            maxLiveScore = liveScore;
        }
    }

    for (int i = 0; i < nbPlayers; i ++){
        int score = scoreCalculation((player + i));

        int playerLiveScore = player[i].gameScore;
        if (player[i].hasFinishedSet == 1 && player[i].nbCards != 0) {
            playerLiveScore += score;
        }

        if(playerLiveScore == maxLiveScore && maxLiveScore != 0){
            printf(" ["GOLD"%11s"RESET"] : ", player[i].username);    
        }
        else{
            printf(" [%11s] : ", player[i].username);
        }

        if (player[i].hasFinishedSet == 0){
            printf("%3d pts (+%3d)  <"GREEN" Joue "RESET">", player[i].gameScore, score);
        }
        else if(player[i].nbCards != 0){
            printf("%3d pts ( 0 )  <"GREY"Arrêté"RESET"> ", playerLiveScore);
        }
        else{
            printf("%3d pts ( 0 )  <"RED"Eliminé"RESET">", player[i].gameScore);
        }
        
        if (i % 2 == 0 && (i + 1) < nbPlayers) {
            printf("  | ");
        } else {
            printf("\n");
        }
    }

}

void displayPlayerHand(const Player* player){
    printf("\n 🎯 %s, c'est à ton tour ! Voici ta main :\n\n", player->username);
            
    for(int card = 0; card < player->nbCards; card++){
        printf(" ╭─────╮ ");
    }
    printf("\n");

    for(int card = 0; card < player->nbCards; card++){
        if(player->hand[card]->type == 0){
            printf(" │ " BLUE "%3s" RESET  " │ ", player->hand[card]->display);
        }
        else{
            printf(" │ " YELLOW "%3s" RESET  " │ ", player->hand[card]->display);
        }
    }
    printf("\n");
    
    for(int card = 0; card < player->nbCards; card++){
        printf(" ╰─────╯ ");
    }
    printf("\n\n");

    int currentScore = scoreCalculation(player);
    printf(" 📊 Valeur de ta main actuelle : %d pts\n\n", currentScore);
}

void displayMenu(){
    CLEAR_SCREEN();
    printf("=========================================================================================\n");
    printf("                                      🃏 FlipTech 🃏\n");
    printf("=========================================================================================\n\n");
    printf("  [ 1 ] Jouer une nouvelle partie\n");
    printf("  [ 2 ] Lire les regles du jeu\n");
    printf("  [ 3 ] Quitter le jeu\n");
    printf("\n=========================================================================================\n");
}

void displayRules(){
    CLEAR_SCREEN();
    printf("=========================================================================================\n");
    printf("                                    📜 REGLES DU JEU 📜                      \n");
    printf("=========================================================================================\n\n");
    printf(" Le but est d'atteindre 200 points le premier.\n\n");
    printf(" 1. A chaque tour, choisissez de piocher (o) ou de vous arrêter (n).\n");
    printf(" 2. Les cartes Chiffres s'additionnent.\n");
    printf(" 3. Les cartes Bonus s'ajoutent à la fin de la manche.\n");
    printf(" 4. La carte x2 double la valeur de tous vos chiffres !\n\n");
    printf(" ⚠️  ATTENTION : Si vous piochez un chiffre que vous possédez déjà,\n");
    printf(" vous êtes éliminé de la manche et marquez 0 point pour la manche.\n\n");
    printf(" 🎰 FLIP 7 : Si vous accumulez 7 chiffres différents, vous gagnez \n");
    printf(" immédiatement la manche avec un bonus de +15 points !\n\n");
    printf("=========================================================================================\n");
    printf(" Appuyez sur [Entrée] pour retourner au menu principal...");
    
    while(getchar() != '\n');
}

void displayHeaderInGame(int nbSet, int remainingCards){
    CLEAR_SCREEN();
    printf("=========================================================================================\n");
    printf("                                      🃏 FlipTech 🃏\n");
    printf("=========================================================================================\n");
    if(remainingCards <= 3){
            printf(" [ MANCHE %d ]                                              Pioche : "RED"%d cartes restantes"RESET"\n", nbSet, remainingCards);
    }
    else{
        printf(" [ MANCHE %d ]                                              Pioche : %d cartes restantes\n", nbSet, remainingCards);
    }
    printf("-----------------------------------------------------------------------------------------\n");
}

void displayStats(const float* stats, const Card* all_card){
    printf("\n ╭──────────────────────────────────────────────────────────╮\n");
    printf(" │ 🎲 PROBABILITES DE PIOCHE                                │\n");
    printf(" ╰──────────────────────────────────────────────────────────╯\n\n");

    // 1. Link stats to the display of the card
    StatPair pairs[SIZE_UNIQUE_CARDS];
    for(int i = 0 ; i < SIZE_UNIQUE_CARDS ; i++){
        strcpy(pairs[i].display, all_card[i].display);
        pairs[i].prob = stats[i];
    }

    // 2. Sort
    quickSort(pairs, 0, SIZE_UNIQUE_CARDS-1);


    // 3. Display in 3 col
    // (arround to the int superior)
    int numRows = (SIZE_UNIQUE_CARDS + 2) / 3;

    for(int row = 0; row < numRows; row++){
        
        for(int col = 0; col < 3; col++){
           
            int index = row + (col * numRows); 
            
            if(index < SIZE_UNIQUE_CARDS){
                printf(" %2d. [%3s] : %6.2f %%", index + 1, pairs[index].display, pairs[index].prob);
                
                if(col < 2){
                    printf("   ║  ");
                }
            }
        }
        printf("\n");
    }
    printf("-----------------------------------------------------------------------------------------\n");
}

void displayHeader(){
    CLEAR_SCREEN();
    printf("=========================================================================================\n");
    printf("                                      🃏 FlipTech 🃏\n");
    printf("=========================================================================================\n\n");
}

void displayEndGame(Player* player, int nbPlayers){
     CLEAR_SCREEN();
     displayHeader();
     
     quickSortScore(player, 0, nbPlayers-1);
     
    if (player[0].gameScore == player[1].gameScore) {
        printf("\n                      🤝 MATCH NUL - ÉGALITÉ PARFAITE 🤝\n\n");
    } 
    else{
        printf("\n                                👑 VAINQUEUR : %s 👑\n\n\n", player[0].username);
    }

    printf("                         ========== SCORE DES JOUEURS ==========\n\n");

    for(int i = 0; i < nbPlayers; i++){
        if(player[i].gameScore == player[0].gameScore) {
            printf("                     %d.    ["GOLD"%11s"RESET"] :   %3d pts\n", i+1, player[i].username, player[i].gameScore);
        } 
        else{
            printf("                     %d.    [%11s] :   %3d pts\n", i+1, player[i].username, player[i].gameScore);
        }
    }
}
