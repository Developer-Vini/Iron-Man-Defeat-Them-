#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"

Player loadPlayer(const char *path);
void updatePlayer(Player *player, float deltaTime);
void drawPlayer(const Player *player);
void unloadPlayer(Player *player);

#endif
