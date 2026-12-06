#include "../include/laser.h"
#include "../include/libs/raymath.h"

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
void fireLasers(Laser *lasers, const Player *player, Vector3 animTarget){

}