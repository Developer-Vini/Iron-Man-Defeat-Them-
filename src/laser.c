#include "../include/laser.h"
#include "../include/libs/raymath.h"

#define MUZLE_HEIGHT 1.7

static void spawLaser(Laser *lasers, Vector3 from, Vector3 animTarget){
    for(int i = 0; i < 16; i++){
        if(lasers[i].active) continue;

        lasers[i].position = from;
        lasers[i].direction = Vector3Normalize(Vector3Subtract(animTarget, from));
        lasers[i].life = 1.5;
        lasers[i].active;
        return;
    }
}

static Vector3 muzlePoistion(const Player *player, float side){
    Vector3 front = {sinf(player->angleLook), 0.0f, cosf(player->angleLook)};
    Vector3 right = {-cosf(player->angleLook), 0.0f, sinf(player->angleLook)};

    Vector3 position = player->position;
    position = Vector3Add(position, Vector3Scale(front, 1.5 * player->scale));
    position = Vector3Add(position, Vector3Scale(right, side * player->scale));
    position.y += MUZLE_HEIGHT * player->scale;

    return position;
}
void fireLasers(Laser *lasers, const Player *player, Vector3 animTarget){

}