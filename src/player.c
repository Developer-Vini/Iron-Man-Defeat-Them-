#include "../include/player.h"

Player loadPlayer(const char *path){
    Player player = { 0 };

    player.model = LoadModel(path);

    BoundingBox caixa = GetModelBoundingBox(player.model);
    float height = caixa.max.y - caixa.min.y;

    player.scale =  (height > 0.0f) ? 1.8 / height : 1.0f;
    player.position = (Vector3){0.0f, -caixa.min.y * player.scale, 0.0f};
    player.rotation = 90.0f;
    
    return player;
}
void drawPlayer(const Player *player){
    Vector3 eixoY = { 0.0f, 1.0f, 0.0f};
    Vector3 scale = { player->scale, player->scale, player->scale};

    DrawModelEx(player->model, player->position, eixoY, player->rotation, scale, WHITE);
}
void unloadPlayer(Player *player){
    UnloadModel(player->model);
}
