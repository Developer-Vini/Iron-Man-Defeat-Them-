#include "../include/enemy.h"
#include "../include/libs/raymath.h"

void spawnEnemies(Enemy *enemies, int count){
    for(int i = 0; i < count; i++){
        float angle = (2.0f * PI / count) * i;
        enemies[i] = (Enemy){
            .position = {sinf(angle) * 15.0f, 1.5f, cosf(angle) * 15.0f}, .speed = 2.0f, .radius = 0.6f, .health = 3, .alive = true
        };
    }
}

void drawEnemies(const Enemy *enemies, int count){
    for(int i = 0; i < count; i++){
        if(!enemies[i].alive) continue;
        DrawSphere(enemies[i].position, enemies[i].radius, RED);
        DrawSphereWires(enemies[i].position, enemies[i].radius, 8, 8, MAROON);
    }
}

void updateEnemies(Enemy *enemies, int count, Vector3 target, float deltaTime){
    const float stopDistance = 2.0f;

    for(int i = 0; i < count; i++){
        if(!enemies[i].alive) continue;

        Vector3 toPlayer = Vector3Subtract(target, enemies[i].position);
        toPlayer.y = 0.0f;
        float distance = Vector3Length(toPlayer);
    
        if(distance > stopDistance){
            Vector3 direction = Vector3Scale(toPlayer, 1.0f / distance);
            Vector3 step = Vector3Scale(direction, enemies[i].speed * deltaTime);
            enemies[i].position = Vector3Add(enemies[i].position, step);
        }
    }
}
