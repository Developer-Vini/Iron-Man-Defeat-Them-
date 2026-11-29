#include "../include/camera.h"
#include "../include/libs/raymath.h"

Camera3D createCamera(void){
    int fovy = 65.0f;
    int projection = CAMERA_PERSPECTIVE;

    Camera3D camera = { 0 };
    camera.fovy = fovy;
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.projection = projection;
    return camera;
}
void controlMouse(ConfigCamera *config, Player *player){
    Vector2 mouse = GetMouseDelta();

    player->angleLook -= mouse.x * config->sensitivity;
    config->inclined -= mouse.y * config->sensitivity;
    config->inclined = Clamp(config->inclined, -0.6f, 0.5f);
}
void updateCamera(Camera3D *camera, const ConfigCamera *config, Vector3 target, float angleLook){
    Vector3 right = {-cosf(angleLook), 0.0f, sinf(angleLook)};
    Vector3 look = {sinf(angleLook) * cosf(config->inclined), sinf(config->inclined), cosf(angleLook) * cosf(config->inclined)};
    
    Vector3 beer = Vector3Add(target,  Vector3Scale(right, config->ombro));
    beer.y += config->height;

    camera->position = Vector3Subtract(beer, Vector3Scale(look, config->distance));
    camera->target = Vector3Add(beer, Vector3Scale(look, 3.0f));
}
