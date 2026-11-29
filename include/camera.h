#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"
#include "raymath.h"

typedef struct{
    Camera3D Camera;
    int cameraMode;
    /* data */
}GameCamera;

void initCamera(GameCamera *camera, Vector3 position, Vector3 target);




#endif