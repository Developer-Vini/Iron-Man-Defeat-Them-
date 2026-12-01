#ifndef ENEMY_H
#define ENEMY_H

#include "types.h"

typedef struct{
    Vector3 position;
    float speed;
    float radius;
    int health;
    bool alive;
}Enemy;

void spawnEnemies(Enemy *enemies, int count);
void drawEnemies(const Enemy *enemies, int count);

#endif