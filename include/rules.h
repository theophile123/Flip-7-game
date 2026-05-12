#ifndef RULES_H
#define RULES_H

#include "player.h"
#include "card.h"

int checkFlip7(Player* p);

int scoreCalculation(const Player* p);

int tie(Player* player, int nbPlayers);

Player* winner(Player* player, int nbPlayers);

int askOorN();

#endif