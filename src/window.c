#include "window.h"

void startWindow(void){
    InitWindow(800, 600, "Iron Man: Defeat Them");
    SetTargetFPS(60);
}
void drawGame(Camera3D camera, const Player *player){
    BeginDrawing();
    ClearBackground(RAYWHITE);
        BeginMode3D(camera);
            //desenharChao();
            //desenharJogador(jogador);            
        EndMode3D();
        DrawFPS(10, 10);
    EndDrawing();
}

void closeWindow(void){
    CloseWindow();
}
