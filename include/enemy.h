#ifndef ENEMY_H
#define ENEMY_H

#include "types.h"
#define MAX_ENEMIES 8
typedef struct{
    Vector3 position;
    float speed;
    float angle;
    float radius;
    int health;
    bool alive;
}Enemy;

typedef enum {
    ENEMY_IDLE,
    ENEMY_CHASE,
    ENEMY_ATTACK,
    ENEMY_HIT,
}

typedef struct {
    Model model;
    float scale;
    float groundY;
    float facingOffset;

    ModelAnimation *anims;
    int animCount;
    int walkAnim;
    float frame;
} EnemyModel;

EnemyModel loadEnemyModel(const char *path, float height, float facingOffset);
void drawEnemies(const Enemy *enemies, int count, const EnemyModel *enemyModel);
void unloadEnemyModel(EnemyModel *enemyModel);
void spawnEnemies(Enemy *enemies, int count);
void updateEnemies(Enemy *enemies, int count, Vector3 target, float deltaTime);
void updateEnemyModel(EnemyModel *enemyModel, float deltaTime);

void damageEnemiesInRange(Enemy *enemies, int count, Vector3 origin, float angleLook, float range, int damage);

#endif
