#ifndef RULES_H
#define RULES_H

#include "player.h"

int checkFlip7(const Player* p);

int scoreCalculation(const Player* p);

int tie(Player* player, int nbPlayers);

int askOorN();

int partitionScore(Player* array, int start, int end);

void quickSortScore(Player* array, int start, int end);

#endif
