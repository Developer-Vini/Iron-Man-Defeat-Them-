#include "../include/camera.h"
#include "../include/win/window.h"
#include "../include/player.h"

int main(){
    startWindow();

    Player player = loadPlayer("assets/3DModels/iron.glb");
    ConfigCamera config = { 0.12f, 2.05f, 22.98f};
    Camera3D camera = createCamera();

    while (!WindowShouldClose()){
        updatePlayer(&player, GetFrameTime());

        Vector3 target = {player.position.x, 0.0f, player.position.z};
        updateCamera(&camera, &config, target);
        drawGame(camera, &player);
    }
    
    unloadPlayer(&player);
    CloseWindow();
    return 0;
}
