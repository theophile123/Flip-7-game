#include <stdio.h>

#include "display.h"

void displayPlayerHand(Player *player){
    printf("\n%s : ", player->pseudo);
    printf("\n");
            
    for(int card = 0; card < player->nbCards; card ++){
        printf(" ____");
        printf("   ");
    }
    printf("\n");
    for(int card = 0; card < player->nbCards; card++){
        printf("|    |  ");
    }
    printf("\n");
    for(int card = 0; card < player->nbCards; card++){
        printf("|%3s |  ", player->hand[card]->display);
    }
    printf("\n");
    for(int card = 0; card < player->nbCards; card ++){
        printf("|____|  ");    
    }
    printf("\n");

}

void displayScore(Player* p){
    printf("\nScore de %s : %d\n", p->pseudo, p->gameScore);
}

void displayWinner(Player* winner){
    printf("\n%s gagne la partie avec %d points !\n", winner->pseudo, winner->gameScore);
}

void displayMenu(){
    printf(CLEAR_SCREEN);
        printf("====================================================================\n");
        printf("                           🃏 FlipTech 🃏                          \n");
        printf("====================================================================\n\n");
        printf("  [ 1 ] Jouer une nouvelle partie\n");
        printf("  [ 2 ] Lire les regles du jeu\n");
        printf("  [ 3 ] Quitter le jeu\n");
        printf("\n====================================================================\n");
}

void displayRules(){
    printf(CLEAR_SCREEN);
    printf("====================================================================\n");
    printf("                           📜 REGLES DU JEU 📜                      \n");
    printf("====================================================================\n\n");
    printf(" Le but est d'atteindre 200 points le premier.\n\n");
    printf(" 1. A chaque tour, choisissez de piocher (o) ou de vous arrêter (n).\n");
    printf(" 2. Les cartes Chiffres s'additionnent.\n");
    printf(" 3. Les cartes Bonus s'ajoutent à la fin de la manche.\n");
    printf(" 4. La carte x2 double la valeur de tous vos chiffres !\n\n");
    printf(" ⚠️ ATTENTION : Si vous piochez un chiffre que vous possédez déjà,\n");
    printf(" vous êtes éliminé de la manche et marquez 0 point pour la manche.\n\n");
    printf(" 🎰 FLIP 7 : Si vous accumulez 7 chiffres différents, vous gagnez \n");
    printf(" immédiatement la manche avec un bonus de +15 points !\n\n");
    printf("====================================================================\n");
    printf(" Appuyez sur [Entrée] pour retourner au menu principal...");
    
    while(getchar() != '\n');
}