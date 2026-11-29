#ifndef CAMERA_H
#define CAMERA_H

#include "types.h"

Camera3D createCamera(void);
void updateCamera(Camera3D *camera, const ConfigCamera *config, Vector3 alvo);
#endif
