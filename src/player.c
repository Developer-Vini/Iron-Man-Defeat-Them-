#include "../include/player.h"
#include "../include/libs/raymath.h"

Player loadPlayer(const char *path){
    Player player = { 0 };

    player.model = LoadModel(path);

    BoundingBox caixa = GetModelBoundingBox(player.model);
    float height = caixa.max.y - caixa.min.y;

    player.scale =  (height > 0.0f) ? 1.8 / height : 1.0f;
    player.position = (Vector3){0.0f, -caixa.min.y * player.scale, 0.0f};
    player.rotation = 270.0f;

    player.speedRun = 6.0f;
    player.speedWalk = 3.0f;
    
    player.anim = loadAnimator(path);

    return player;
}

void updatePlayer(Player *player, float deltaTime){
    Vector3 front = {sinf(player->angleLook), 0.0f, cosf(player->angleLook)};
    Vector3 right = {-front.z, 0.0f, front.x};
    Vector3 direction = { 0 };
    
    if(IsKeyDown(KEY_W)) direction = Vector3Add(direction, front);
    if(IsKeyDown(KEY_S)) direction = Vector3Subtract(direction, front);
    if(IsKeyDown(KEY_A)) direction = Vector3Subtract(direction, right);
    if(IsKeyDown(KEY_D)) direction = Vector3Add(direction, right);

    float directionLenght = Vector3Length(direction);
    bool moving = directionLenght > 0.0f;

    if(moving) direction = Vector3Scale(direction, 1.0f / directionLenght);

    float speed = IsKeyDown(KEY_LEFT_SHIFT) ? player->speedRun : player->speedWalk;
    player->position = Vector3Add(player->position, Vector3Scale(direction, speed * deltaTime));
    bool running = IsKeyDown(KEY_LEFT_SHIFT);
    bool jumpPressed = IsKeyPressed(KEY_SPACE);

    bool attackPressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    updateAnimator(&player->anim, player->model, moving, running, jumpPressed, attackPressed, deltaTime);
}
void drawPlayer(const Player *player){
    Vector3 eixoY = { 0.0f, 1.0f, 0.0f};
    Vector3 scale = { player->scale, player->scale, player->scale};

    float angle = player->rotation + player->angleLook * RAD2DEG;

    DrawModelEx(player->model, player->position, eixoY, angle, scale, WHITE);
}
void unloadPlayer(Player *player){
    unloadAnimator(&player->anim);
    UnloadModel(player->model);
}
