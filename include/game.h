#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "card.h"

void game(int nbDecks, Card* deck, int nbPlayers, Player* player, const Card* all_card);

#endif