#include "../include/libs/raylib.h"
#include "../include/cenario.h"

void drawFloor(void){
    DrawPlane((Vector3){0.0f, -0.01f, 0.0f}, (Vector2){50.0f, 50.0f}, LIGHTGRAY);    
    DrawGrid(50, 1.0f);
}
