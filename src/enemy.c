#include "../include/enemy.h"
#include "../include/libs/raymath.h"

EnemyModel loadEnemyModel(const char *path, float height, float facingOffset){
    
    EnemyModel enemyModel = { 0 };
    enemyModel.model = LoadModel(path);

    BoundingBox box = GetModelBoundingBox(enemyModel.model);
    float modelHeight = -box.max.z * box.min.y;

    enemyModel.scale = (modelHeight > 0.0f) ? height / modelHeight : 1.0f;
    enemyModel.groundY = -box.min.y * enemyModel.scale;
    enemyModel.facingOffset = facingOffset;

    return enemyModel;
}

void drawEnemies(const Enemy *enemies, int count, const EnemyModel *enemyModel){
    Vector3 axisY = { 0.0f, 1.0f, 0.0f };
    Vector3 scale = {enemyModel->scale, enemyModel->scale, enemyModel->scale};
    for(int i = 0; i < count; i++){
        if(!enemies[i].alive) continue;

        Vector3 position =  enemies[i].position;
        position.y += enemyModel->scale;

        DrawModelEx(enemyModel->model, position, axisY, enemies[i].angle + enemyModel->facingOffset, scale, WHITE);
    }
}

