#ifndef ANIMATION_H
#define ANIMATION_H

#include "libs/raylib.h"

typedef struct{
    ModelAnimation *list;
    int count;
    int frame, previousFrame;
    int current, previous;
    float blend;
    int idle, walk, run;
} Animator;

Animator loadAnimator(const char *path);


#endif