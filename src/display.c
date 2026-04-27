#include <stdio.h>

#include "display.h"
#include "rules.h"

void displayPlayersStatus(int nbPlayers, Player* player){
    for (int i = 0; i < 50; i ++){
        printf("-");
    }
    printf("\n");
    printf("STATUT DES JOUEURS : \n");
    for (int i = 0; i < nbPlayers; i ++){
        printf("[%s]: %d pts (+%d)   ", player[i].username, scoreCalculation((player + i)), player[i].setScore);
        i += 1;
        printf("|");
        printf("[%s]: %d pts (+%d)   ", player[i].username, scoreCalculation((player + i)), player[i].setScore);
        printf("\n");
    }

}

void displayPlayerHand(Player* player){
    printf("\n %s, c'est à ton tour ! Voici ta main :\n\n", player->username);
    printf("\n");
            
    for(int card = 0; card < player->nbCards; card++){
        printf(" ╭─────╮ ");
    }
    printf("\n");

    for(int card = 0; card < player->nbCards; card++){
        if(player->hand[card]->type == 0){
            printf(" | " BLUE "%-3s" RESET  " | ", player->hand[card]->display);
        }
        else{
            printf(" | " YELLOW "%-3s" RESET  " | ", player->hand[card]->display);
        }
    }
    printf("\n");
    
    for(int card = 0; card < player->nbCards; card++){
        printf(" ╰─────╯ ");    
    }
    printf("\n");

    int currentScore = scoreCalculation(player);
    printf(" 📊 Valeur de ta main actuelle : %d pts\n\n", currentScore);
}

void displayScore(Player* p){
    printf("\nScore de %s : %d\n", p->username, p->gameScore);
}

void displayWinner(Player* winner){
    printf("\n%s gagne la partie avec %d points !\n", winner->username, winner->gameScore);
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
    printf(" ⚠️  ATTENTION : Si vous piochez un chiffre que vous possédez déjà,\n");
    printf(" vous êtes éliminé de la manche et marquez 0 point pour la manche.\n\n");
    printf(" 🎰 FLIP 7 : Si vous accumulez 7 chiffres différents, vous gagnez \n");
    printf(" immédiatement la manche avec un bonus de +15 points !\n\n");
    printf("====================================================================\n");
    printf(" Appuyez sur [Entrée] pour retourner au menu principal...");
    
    while(getchar() != '\n');
}