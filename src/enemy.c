#include "../include/enemy.h"
#include "../include/libs/raymath.h"
#include <stddef.h>
#include <string.h>

static int findEnemyAnimation(const EnemyModel *enemyModel, const char *name){
    for(int i = 0; i < enemyModel->animCount; i++){
        if(strcmp(enemyModel->anims[i].name, name) == 0){
            return i;
        }
    }
    return -1;
}
EnemyModel loadEnemyModel(const char *path, float height, float facingOffset){
    
    EnemyModel enemyModel = { 0 };
    enemyModel.model = LoadModel(path);

    BoundingBox box = GetModelBoundingBox(enemyModel.model);
    float modelHeight = box.max.y * box.min.y;

    enemyModel.scale = (modelHeight > 0.0f) ? height / modelHeight : 1.0f;
    enemyModel.groundY = -box.min.y * enemyModel.scale;
    enemyModel.facingOffset = facingOffset;

    enemyModel.anims = LoadModelAnimations(path, &enemyModel.animCount);
    enemyModel.idleAnim = findEnemyAnimation(&enemyModel, "Idle");
    enemyModel.chaseAnim = findEnemyAnimation(&enemyModel, "Charging");
    enemyModel.attackAnim = findEnemyAnimation(&enemyModel, "Attack");
    enemyModel.hitAnim = findEnemyAnimation(&enemyModel, "Hit");
    
    return enemyModel;
}
static int animForState(const EnemyModel *enemyModel, EnemyState state){
    switch(state){
        case ENEMY_CHASE:
            return enemyModel->chaseAnim;
        case ENEMY_ATTACK:
            return enemyModel->attackAnim;
        case ENEMY_HIT:
            return enemyModel->hitAnim;
        default:
            return enemyModel->idleAnim;
    }
}
void spawnEnemies(Enemy *enemies, int count){
    for(int i = 0; i < count; i++){
        float angle = (2.0f * PI / count) * i;
        enemies[i] = (Enemy){
            .position = {sinf(angle) * 15.0f, 1.0f, cosf(angle) * 15.0f}, .speed = 2.0f, .radius = 0.6f, .health = 3, .alive = true
        };
    }
}

static void setEnemyState(Enemy *enemy, EnemyState state){
    if(enemy->state == state) return;
    enemy->state = state;
    enemy->frame = 0.0f;
}

void updateEnemyModel(EnemyModel *enemyModel, float deltaTime){
    if(enemyModel->walkAnim < 0) return;

    ModelAnimation anim = enemyModel->anims[enemyModel->walkAnim];
    if(anim.keyframeCount <= 0) return;

    enemyModel->frame += 30.0f * deltaTime;
    enemyModel->frame = fmodf(enemyModel->frame, (float)anim.keyframeCount);
    UpdateModelAnimation(enemyModel->model, anim, enemyModel->frame);
}
void updateEnemies(Enemy *enemies, int count, const EnemyModel *enemyModel, Vector3 target, float deltaTime){
    const float attackRange = 2.0f;
    const float minDistance = 1.5f;
    const float aggroRange = 20.0f;

    for(int i = 0; i < count; i++){
        Enemy *enemy = &enemies[i];

        if(!enemy->alive) continue;

        Vector3 toPlayer = Vector3Subtract(target, enemies[i].position);
        toPlayer.y = 0.0f;
        float distance = Vector3Length(toPlayer);
        
        if(distance > 0.001f) enemy->angle = atan2f(toPlayer.x, toPlayer.z) * RAD2DEG;

        if(enemy->state == ENEMY_HIT){
            enemy->hitTimer -= deltaTime;
            if(enemy->hitTimer <= 0.0f) setEnemyState(enemy, ENEMY_IDLE);
        }else if(distance <= attackRange){
            setEnemyState(enemy, ENEMY_ATTACK);
        }else if(distance <= aggroRange){
            setEnemyState(enemy, ENEMY_CHASE);
            Vector3 direction = Vector3Scale(toPlayer, 1.0f / distance);
            Vector3 step = Vector3Scale(direction, enemy->speed * deltaTime);
            enemy->position = Vector3Add(enemy->position, step);
        }else{
            setEnemyState(enemy, ENEMY_IDLE);
        }

        int animIndex = animForState(enemyModel, enemy->state);
        if(animIndex >= 0){
            int frames = enemyModel->anims[animIndex].keyframeCount;
            enemy->frame += 30.0f * deltaTime;
            if(frames > 0) enemy->frame = fmodf(enemy->frame, (float)frames);
        }
    }

    for(int i = 0; i < count; i++){
        if(!enemies[i].alive) continue;
        for(int j = i + 1; j < count; j++){
            if(!enemies[j].alive) continue;
            Vector3 diff = Vector3Subtract(enemies[i].position, enemies[j].position);
            diff.y = 0.0f;
            float distance = Vector3Length(diff);
    
            if(distance < minDistance){
                Vector3 push = (distance > 0.001f) ? Vector3Scale(diff, 1.0f / distance) : (Vector3){1.0f, 0.0f, 0.0f};
                float over = (minDistance - distance) * 0.5f;
                //Vector3 direction = Vector3Scale(toPlayer, 1.0f / distance);
                //Vector3 step = Vector3Scale(direction, enemies[i].speed * deltaTime);
                enemies[j].position = Vector3Add(enemies[j].position, Vector3Scale(push, over));
                enemies[j].position = Vector3Subtract(enemies[j].position, Vector3Scale(push, over));
            }
        }
    }
}

void damageEnemiesInRange(Enemy *enemies, int count, Vector3 origin, float angleLook, float range, int damage){
    Vector3 front = { sinf(angleLook), 0.0f, cosf(angleLook)};

    for(int i = 0; i < count; i++){
        if(!enemies[i].alive) continue;

        Vector3 toEnemy = Vector3Subtract(enemies[i].position, origin);
        toEnemy.y = 0.0f;
        float distance = Vector3Length(toEnemy);

        if(distance > range) continue;

        if(distance > 0.001f){
            Vector3 direction = Vector3Scale(toEnemy, 1.0f / distance);
            if(Vector3DotProduct(front, direction) < 0.5f) continue;
        }

        enemies[i].health -= damage;
        if(enemies[i].health <= 0) {
            enemies[i].alive = false;
        }else{
            enemies[i].state = ENEMY_HIT;
            enemies[i].frame = 0.0f;
            enemies[i].hitTimer = 0.267;
        }
    }
}

void unloadEnemyModel(EnemyModel *enemyModel){
    if(enemyModel->anims != NULL) UnloadModelAnimations(enemyModel->anims, enemyModel->animCount);
    UnloadModel(enemyModel->model);
}
void drawEnemies(const Enemy *enemies, int count, const EnemyModel *enemyModel){
    Vector3 axisY = { 0.0f, 1.0f, 0.0f };
    Vector3 scale = {enemyModel->scale, enemyModel->scale, enemyModel->scale};
    for(int i = 0; i < count; i++){
        if(!enemies[i].alive) continue;

        int animIndex = animForState(enemyModel, enemies[i].state);
        if(animIndex >= 0){
            UpdateModelAnimation(enemyModel->model, enemyModel->anims[animIndex], enemies[i].frame);
        }

        Vector3 position =  enemies[i].position;
        position.y += enemyModel->groundY;

        DrawModelEx(enemyModel->model, position, axisY, enemies[i].angle + enemyModel->facingOffset, scale, WHITE);
    }
}

