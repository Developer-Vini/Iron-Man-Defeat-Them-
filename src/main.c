#include "../include/camera.h"
#include "../include/win/window.h"
#include "../include/player.h"

int main(){
    startWindow();

    Player player = loadPlayer("assets/3DModels/iron.glb");
    ConfigCamera config = {
        .ombro = 0.6f, .height = 1.8f, .distance = 3.0f, .inclined = -0.05f, .sensitivity = 0.003f
    };
    Camera3D camera = createCamera();

    while (!WindowShouldClose()){
        controlMouse(&config, &player);
        updatePlayer(&player, GetFrameTime());

        Vector3 target = {player.position.x, 0.0f, player.position.z};
        updateCamera(&camera, &config, target, player.angleLook);
        drawGame(camera, &player);
    }
    
    unloadPlayer(&player);
    CloseWindow();
    return 0;
}
