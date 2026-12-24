#include "../include/raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define FLOOR 350
#define SIZE 40

int main(void){
 
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Before the Sound");
    SetTargetFPS(60);

    float speedY = 0;
    const float gravity = 2500;
    const float forceJump = -500;
    bool onFloor = true;
    float y = FLOOR - SIZE;

    while (!WindowShouldClose()){

        float deltaTime = GetFrameTime();

        if(IsKeyPressed(KEY_SPACE) && onFloor){
            speedY = forceJump;
            onFloor = false;
        }
        
        speedY += gravity * deltaTime;
        y += speedY * deltaTime;

        if(y >= FLOOR - SIZE){
            y = FLOOR - SIZE;
            speedY = 0;
            onFloor = true;
        }

        BeginDrawing();
            ClearBackground((Color){20, 25, 35, 255});

            DrawRectangle(0, FLOOR, SCREEN_WIDTH, SCREEN_HEIGHT - FLOOR, PURPLE);
            DrawRectangle(100, y, SIZE, SIZE, SKYBLUE);
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}