#include "../include/camera.h"
#include "../include/win/window.h"
#include "../include/player.h"

int main(){
    startWindow();

    Player player = loadPlayer("assets/3DModels/iron.glb");
    ConfigCamera config = { 0.12f, 2.05f, 22.98f};
    Camera3D camera = createCamera();

    while (!WindowShouldClose()){
        updateCamera(&camera, &config, (Vector3){0.0f, 0.0f, 0.0f});
        drawGame(camera, &player);
    }
    
    unloadPlayer(&player);
    CloseWindow();
    return 0;
}
