#include "../include/player.h"
#include "../include/libs/raymath.h"

Player loadPlayer(const char *path){
    Player player = { 0 };

    player.model = LoadModel(path);

    BoundingBox caixa = GetModelBoundingBox(player.model);
    float height = caixa.max.y - caixa.min.y;

    player.scale =  (height > 0.0f) ? 1.8 / height : 1.0f;
    player.position = (Vector3){0.0f, -caixa.min.y * player.scale, 0.0f};
    player.rotation = 90.0f;

    player.speedRun = 6.0f;
    player.speedWalk = 3.0f;
    
    return player;
}

void updatePlayer(Player *player, float deltaTime){
    Vector3 direction = { 0 };
    
    if(IsKeyDown(KEY_W)) direction.z -= 1.0f;
    if(IsKeyDown(KEY_S)) direction.z += 1.0f;
    if(IsKeyDown(KEY_A)) direction.x += 1.0f;
    if(IsKeyDown(KEY_D)) direction.x -= 1.0f;

    direction = Vector3Normalize(direction);

    float speed = IsKeyDown(KEY_LEFT_SHIFT) ? player->speedRun : player->speedWalk;
    player->position = Vector3Add(player->position, Vector3Scale(direction, speed * deltaTime));
}
void drawPlayer(const Player *player){
    Vector3 eixoY = { 0.0f, 1.0f, 0.0f};
    Vector3 scale = { player->scale, player->scale, player->scale};

    DrawModelEx(player->model, player->position, eixoY, player->rotation, scale, WHITE);
}
void unloadPlayer(Player *player){
    UnloadModel(player->model);
}
