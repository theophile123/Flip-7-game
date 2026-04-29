#ifndef CARD_H
#define CARD_H

#define SIZE_DECK_BASE 85
#define SIZE_UNIQUE_CARDS 19
#define SIZE_NUMBER_CARDS 13

typedef struct{
    int value; // data use for calculs
    char display[4]; // data use for display 
    int type; // 0 = Number ; 1 = Bonus ; 2 = Multiplier
}Card;

Card* initAllCard();

Card* createDeck(Card* all_card, int nbDeck);  // DECKKKK

void PrintDeckTest(Card* deck, int nbDesk); // just for test

void Shuffle(Card* deck, int nbDeck);

float* probabilities(Card* AllCards, Card* deck, int* indexDeck, int nbCardsDeck, int* remainingCards);

typedef struct {
    char display[4];
    float prob;
} StatPair;

int partition(StatPair* array, int start, int end);

void quickSort(StatPair* array, int start, int end);

#endif
