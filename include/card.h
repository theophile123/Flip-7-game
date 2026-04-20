#ifndef CARD_H
#define CARD_H

#include "player.h"

typedef struct{
    int value; // data use for calculs
    char display[4]; // data use for display 
}Card;

int All_card(Card** all_card);

int Deck(Card all_card[], Card** deck, int nbDeck);  // DECKKKK

void PrintDeckTest(Card *deck, int nbDesk); // just for test


void MixAllCard(Card *deck, int nbDeck);


void game(int nbDecks, Card* deck, int nbPlayers, Player* player);

#endif
