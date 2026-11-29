#include "../include/camera.h"

Camera3D createCamera(void){
    int fovy = 65.0f;
    int projection = CAMERA_PERSPECTIVE;

    Camera3D camera = { 0 };
    camera.fovy = fovy;
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.projection = projection;
    return camera;
}

void updateCamera(Camera3D *camera, const ConfigCamera *config, Vector3 alvo){
    float x = alvo.x - config->ombro;
    float y = alvo.y + config->height;

    camera->target = (Vector3){x, y, alvo.z - config->distance};
    camera->position = (Vector3){x, y - 0.2f, alvo.z + 3.0f};
}
