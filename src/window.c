#include "../include/win/window.h"
#include "../include/player.h"
#include "../include/cenario.h"

void startWindow(void){
    InitWindow(800, 600, "Iron Man: Defeat Them");
    SetTargetFPS(60);
    DisableCursor();
}
void drawGame(Camera3D camera, const Player *player, const Enemy *enemies, int count, const EnemyModel *enemyModel, const Laser *lasers){
    BeginDrawing();
    ClearBackground(RAYWHITE);
        BeginMode3D(camera);
            drawFloor();
            drawPlayer(player);      
            drawEnemies(enemies, count, enemyModel);      
            drawLasers(lasers);
            EndMode3D();
            // DrawCircleLines(GetScreenWidth() / 2, GetScreenHeight() / 2, 7, BLACK);
            DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 2, BLACK);
        DrawFPS(10, 10);
    EndDrawing();
}
void closeWindow(void){
    CloseWindow();
}
