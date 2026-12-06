#ifndef LASER_H
#define LASER_H

#include "enemy.h"

typedef struct {
    Vector3 position;
    Vector3 direction;

    bool active;
    /* data */
}Laser;

void fireLasers(Laser *lasers, const Player *player, Vector3 animTarget);


#endif