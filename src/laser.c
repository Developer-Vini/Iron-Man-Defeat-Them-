#include "../include/laser.h"
#include "../include/libs/raymath.h"

#define MUZLE_HEIGHT 1.7f
#define LASER_LIFE 1.5f
#define MUZLE_FOWARD 1.5f
#define MAX_LASER 16
#define RIGHT_HAND 0.27f
#define LEFT_HAND -0.10f
#define LASER_SPEED 2.0f
#define LASER_LENGHT 1.5f

static void spawLaser(Laser *lasers, Vector3 from, Vector3 animTarget){
    for(int i = 0; i < MAX_LASER; i++){
        if(lasers[i].active) continue;

        lasers[i].position = from;
        lasers[i].direction = Vector3Normalize(Vector3Subtract(animTarget, from));
        lasers[i].life = LASER_LIFE;
        lasers[i].active = true;
        return;
    }
}

static Vector3 muzlePoistion(const Player *player, float side){
    Vector3 front = {sinf(player->angleLook), 0.0f, cosf(player->angleLook)};
    Vector3 right = {-cosf(player->angleLook), 0.0f, sinf(player->angleLook)};

    Vector3 position = player->position;
    position = Vector3Add(position, Vector3Scale(front, MUZLE_FOWARD * player->scale));
    position = Vector3Add(position, Vector3Scale(right, side * player->scale));
    position.y += MUZLE_HEIGHT * player->scale;

    return position;
}
void fireLasers(Laser *lasers, const Player *player, Vector3 animTarget){
    spawLaser(lasers, muzlePoistion(player, RIGHT_HAND), animTarget);
    spawLaser(lasers, muzlePoistion(player, LEFT_HAND), animTarget);
}
void updateLasers(Laser *lasers, float deltaTime){
    for(int i = 0; i < MAX_LASER; i++){
        if(!lasers[i].active) continue;

        lasers[i].position = Vector3Add(lasers[i].position, Vector3Scale(lasers[i].direction, LASER_SPEED * deltaTime));
        lasers[i].life -= deltaTime;
    
        if(lasers[i].life <= 0.0f){
            lasers[i].active = false;
        }
    }
}

void drawLasers(const Laser *lasers){
    for(int i = 0; i < MAX_LASER; i++){
        if(!lasers[i].active) continue;

        Vector3 head = lasers[i].position;
        Vector3 tail = Vector3Subtract(head, Vector3Scale(lasers[i].direction, LASER_LENGHT));

        DrawCylinderEx(tail, head, 0.06f, 0.06f, 8, (Color){0, 200, 255, 255});
        DrawCylinderEx(tail, head, 0.06f * 0.45f, 0.06f * 0.45f, 8, WHITE);
        DrawSphere(head, 0.06f * 1.4f, (Color){180, 240, 255, 255});
    }
}
