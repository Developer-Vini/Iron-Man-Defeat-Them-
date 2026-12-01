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
