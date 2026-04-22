#ifndef CARD_H
#define CARD_H

#define SIZE_DECK_BASE 85
#define SIZE_UNIQUE_CARDS 19

typedef struct{
    int value; // data use for calculs
    char display[4]; // data use for display 
    int type; // 0 = Number ; 1 = Bonus ; 2 = Multiplier
}Card;

int initAllCard(Card** all_card);

int createDeck(Card all_card[], Card** deck, int nbDeck);  // DECKKKK

void PrintDeckTest(Card* deck, int nbDesk); // just for test

void Shuffle(Card* deck, int nbDeck);

#endif
