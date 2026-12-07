#ifndef LASER_H
#define LASER_H

#include "enemy.h"

typedef struct {
    Vector3 position;
    Vector3 direction;

    bool active;
    float life;
}Laser;

void fireLasers(Laser *lasers, const Player *player, Vector3 animTarget);
void updateLasers(Laser *lasers, float deltaTime);
void drawLasers(const Laser *lasers);

#endif
