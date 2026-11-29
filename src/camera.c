#include "camera.h"

Camera3D createCamera(void){
    int fovy = 65.0f;
    int projection = CAMERA_PERSPECTIVE;

    Camera3D camera = { 0 };
    camera.fovy = fovy;
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.projection = projection;
    return camera;
}
