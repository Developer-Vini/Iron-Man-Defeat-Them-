#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"

Camera3D createCamera(void);
void controlMouse(ConfigCamera *config, Player *player);
void updateCamera(Camera3D *camera, const ConfigCamera *config, Vector3 target, float angleLook);

#endif