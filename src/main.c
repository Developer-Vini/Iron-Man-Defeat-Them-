#include "raylib.h"

int main(){

    InitWindow(800, 600, "Iron Man: Defeat Them");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        BeginDrawing();
            DrawText("Hello, world", 50, 50, 20, DARKGREEN);
        EndDrawing();
    }
    

    CloseWindow();
    return 0;
}