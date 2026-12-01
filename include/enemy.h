#ifndef ENEMY_H
#define ENEMY_H

#include "types.h"
#define MAX_ENEMIES 8
typedef struct{
    Vector3 position;
    float speed;
    float radius;
    int health;
    bool alive;
}Enemy;

void spawnEnemies(Enemy *enemies, int count);
void drawEnemies(const Enemy *enemies, int count);
void updateEnemies(Enemy *enemies, int count, Vector3 target, float deltaTime);
#endif
