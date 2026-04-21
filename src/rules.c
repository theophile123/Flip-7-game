#include <stdlib.h>

#include "rules.h"

int checkFlip7(Player p){
    int countNumberCards = 0;
            
    for(int card = 0; card < p.nbCards; card++){
        char* currentCard = p.hand[card];

        // Count to know if the player has made a flip7 
        if(currentCard[0] >= '0' && currentCard[0] <= '9'){
            countNumberCards++;
        }
    }

    if(countNumberCards == 7){
        return 1;
    }

    return 0;
}

int scoreCalculation(Player p){
    int score = 0;
    int sumNumbers = 0;
    int sumBonus = 0;
    int multiplier = 1;
    int countNumberCards = 0;

    // Browse the current player's hand
    for(int c = 0; c < p.nbCards; c++){
        char* currentCard = p.hand[c];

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
    score = (sumNumbers * multiplier) + sumBonus;

    // Flip7 bonus
    if(countNumberCards == 7){
        score += 15;
    }

    return score;
}