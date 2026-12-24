#include "../include/raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define FLOOR 350
#define SIZE 40
#define PLAYER_X 100
#define BPM 120.0f
#define SPEED 400.0f
int main(void){
 
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Before the Sound");
    SetTargetFPS(60);

    const float beatDuration = 60.0f / BPM;
    const float midJump = 0.2f;

    const int phase[] = {
        4, 6, 8, 10, 11, 12, 14, 16, 17, 18, 20
    };
    const int total = sizeof(phase) / sizeof(phase[0]);

    float speedY = 0;
    const float gravity = 2500;
    const float forceJump = -500;
    bool onFloor = true;
    float y = FLOOR - SIZE;
    float time = 0;

    while (!WindowShouldClose()){

        float deltaTime = GetFrameTime();
        time += deltaTime;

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

        float position = time / beatDuration;
        float fraction = position - (int)position;

        BeginDrawing();
            ClearBackground((Color){20, 25, 35, 255});

            Color colorFloor = (fraction < 0.2f) ? PURPLE : BLACK;

            DrawRectangle(0, FLOOR, SCREEN_WIDTH, SCREEN_HEIGHT - FLOOR, colorFloor);

            for(int i = 0; i < total; i++){
                float timeBeat = phase[i] * beatDuration;

                float x = PLAYER_X + (SIZE - 20) / 2.0f + (timeBeat + midJump - time) * SPEED;
                
                if(x > -20 && x < SCREEN_WIDTH){
                    DrawRectangle((int)x, FLOOR - 20, 20, 20, ORANGE);
                }

            }

            DrawRectangle(PLAYER_X, (int)y, SIZE, SIZE, SKYBLUE);
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
