#ifndef JOGO_H
#define JOGO_H

#include "../types.h"
#include "../enemy.h"

void startWindow(void);
void drawGame(Camera3D camera, const Player *player, const Enemy *enemies, int count);
void closeWindow(void);

#endif
