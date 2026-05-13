#include <stdio.h>

#include "rules.h"

int checkFlip7(Player* p){
    int countNumberCards = 0;
            
    for(int card = 0; card < p->nbCards; card++){
        const Card* currentCard = p->hand[card];

        // Count to know if the player has made a flip7 
        if(currentCard->type == 0){
            countNumberCards++;
        }
    }

    if(countNumberCards == 7){
        return 1;
    }

    return 0;
}

int scoreCalculation(const Player* p){
    int score = 0;
    int sumNumbers = 0;
    int sumBonus = 0;
    int multiplier = 1;
    int countNumberCards = 0;

    // Browse the current player's hand
    for(int c = 0; c < p->nbCards; c++){
        const Card* currentCard = p->hand[c];

        if(currentCard->type == 0){
            sumNumbers += currentCard->value; 
            countNumberCards++;
        }
        else if(currentCard->type == 1){
            sumBonus += currentCard->value; 
        }
        else if(currentCard->type == 2){
            multiplier *= 2; 
        }
    }

    // Final score calculation (before the flip7 bonus) 
    score = (sumNumbers * multiplier) + sumBonus;

    // Flip7 bonus
    if(countNumberCards == 7){
        score += 15;
    }

    return score;
}

int tie(Player* player, int nbPlayers){

    int maxScore = player[0].gameScore;
    int indexWinner = 0;

    for(int p = 1 ; p < nbPlayers ; p++){
        if(player[p].gameScore > maxScore){
            maxScore = player[p].gameScore;
            indexWinner = p;
        }
    }


    for(int p = 0 ; p < nbPlayers ; p++){
        
        if(p == indexWinner){
            continue;
        }

        if(player[p].gameScore == maxScore){
            return 1;
        }
    }

    return 0;
}

Player* winner(Player* player, int nbPlayers){

    int maxScore = player[0].gameScore;
    int indexWinner = 0;

    for(int p = 1 ; p < nbPlayers ; p++){
        if(player[p].gameScore > maxScore){
            maxScore = player[p].gameScore;
            indexWinner = p;
        }
    }

    return &player[indexWinner];
}

int askOorN(){

    char rep;
    char nextChar;
    int itemsRead;

    do{                       
        nextChar = '\0'; // For avoid infinity loop
            
        itemsRead = scanf("%c%c", &rep, &nextChar);
            
        if(itemsRead == 2 && (rep == 'o' || rep == 'O' || rep == 'n' || rep == 'N') && nextChar == '\n'){
            break;
        }
            
        if(itemsRead != 2 || nextChar != '\n'){
            while(getchar() != '\n');
        }
            
        printf("Mauvaise saisie. Réessayez : "); 
    
    } while(1);

    if(rep == 'o' || rep == 'O'){
        return 1;
    }

    return 0;
}

int partitionScore(Player* array, int start, int end){
    int pivot = array[start].gameScore;
    int inf = start + 1;
    Player temp;
    for(int i = inf ; i <= end ; i++){
        if(array[i].gameScore >= pivot){
            temp = array[i];
            array[i] = array[inf];
            array[inf] = temp;
            inf++;
        }
    }
    temp = array[start];
    array[start] = array[inf - 1];
    array[inf - 1] = temp;

    return inf - 1;
}

void quickSortScore(Player* array, int start, int end){
    if(start < end){
        int pivot = partitionScore(array, start, end);
        quickSortScore(array, start, pivot-1);
        quickSortScore(array, pivot+1, end);
    }
}
