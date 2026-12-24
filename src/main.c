#include "../include/raylib.h"

int main(void){

    InitWindow(800, 450, "Before the Sound");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        BeginDrawing();
            ClearBackground((Color){20, 25, 35, 255});
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}