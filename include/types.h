#ifndef TYPES_H
#define TYPES_H

#include "raylib.h"

typedef struct{
    Model model;
    Vector3 position;
    float rotation;
    float scale;

    float speedWalk;
    float speedRun;
} Player;

typedef struct {
    float ombro;
    float height;
    float distance;
} ConfigCamera;

#endif

