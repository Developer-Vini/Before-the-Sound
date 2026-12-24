#include "../include/raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450

int main(void){
 
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Before the Sound");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        BeginDrawing();
            ClearBackground((Color){20, 25, 35, 255});
        EndDrawing();
    }

    CloseWindow();
    return 0;
}