#ifndef ENEMY_H
#define ENEMY_H

#include "types.h"
#define MAX_ENEMIES 8
typedef enum {
    ENEMY_IDLE,
    ENEMY_CHASE,
    ENEMY_ATTACK,
    ENEMY_HIT,
} EnemyState;
typedef struct{
    Vector3 position;
    float speed;
    float angle;
    float radius;
    int health;
    EnemyState state;
    float frame;
    bool alive;
    float hitTimer;
}Enemy;

typedef struct {
    Model model;
    float scale;
    float groundY;
    float facingOffset;

    ModelAnimation *anims;
    int animCount;
    int walkAnim;
    float frame;
    int idleAnim, chaseAnim, attackAnim, hitAnim;
} EnemyModel;


EnemyModel loadEnemyModel(const char *path, float height, float facingOffset);
void drawEnemies(const Enemy *enemies, int count, const EnemyModel *enemyModel);
void unloadEnemyModel(EnemyModel *enemyModel);
void spawnEnemies(Enemy *enemies, int count);
void updateEnemies(Enemy *enemies, int count, const EnemyModel *enemyModel, Vector3 target, float deltaTime);
//void updateEnemyModel(EnemyModel *enemyModel, float deltaTime);

void damageEnemiesInRange(Enemy *enemies, int count, Vector3 origin, float angleLook, float range, int damage);

#endif
