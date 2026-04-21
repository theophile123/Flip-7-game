#ifndef CARD_H
#define CARD_H

#include "player.h"

#define SIZE_DECK_BASE 85
#define SIZE_UNIQUE_CARDS 19

typedef struct{
    int value; // data use for calculs
    char display[4]; // data use for display 
}Card;

int initAllCard(Card** all_card);

int createDeck(Card all_card[], Card** deck, int nbDeck);  // DECKKKK

void PrintDeckTest(Card *deck, int nbDesk); // just for test


void Shuffle(Card *deck, int nbDeck);


void game(int nbDecks, Card* deck, int nbPlayers, Player* player);

#endif
