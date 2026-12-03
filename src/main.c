#include "../include/camera.h"
#include "../include/win/window.h"
#include "../include/player.h"
#include "../include/enemy.h"

int main(){
    startWindow();

    Player player = loadPlayer("assets/3DModels/iron.glb");
    ConfigCamera config = {
        .ombro = 0.2f, .height = 1.5f, .distance = 1.0f, .inclined = 0.2f, .sensitivity = 0.003f
    };
    Camera3D camera = createCamera();

    Enemy enemies[MAX_ENEMIES]; 
    int enemyCount = 5;
    spawnEnemies(enemies, enemyCount);
    EnemyModel enemyModel = loadEnemyModel("assets/3DModels/Enemy_EyeDrone.gltf", 0.3f, 0.0f);
    while (!WindowShouldClose()){
        controlMouse(&config, &player);
        updatePlayer(&player, GetFrameTime());
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            damageEnemiesInRange(enemies, enemyCount, player.position, player.angleLook, 3.0f, 1.0f);
        }
        updateEnemies(enemies, enemyCount, &enemyModel, player.position, GetFrameTime());
        //updateEnemyModel(&enemyModel, GetFrameTime());
        Vector3 target = {player.position.x, player.position.y - player.groundY, player.position.z};
        updateCamera(&camera, &config, target, player.angleLook);
        drawGame(camera, &player, enemies, enemyCount, &enemyModel);
    }


    unloadPlayer(&player);
    unloadEnemyModel(&enemyModel);
    CloseWindow();
    return 0;
}
