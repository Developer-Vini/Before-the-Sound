#include "../include/raylib.h"

#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define FLOOR 350
#define SIZE 40
#define PLAYER_X 100
#define BPM 120.0f
#define SPEED 800.0f
#define TOTAL 6
#define DELAY 0.0f

Sound CreateClick(void){
    static short samples[2205];

    for(int i = 0; i < 2205; i++){
        float volume = 1.0f - i / 2205.0f;
        samples[i] = (short)(sinf(2 * PI * 1000 * i / 44100.0f) * 12000 * volume);
    }

    Wave wave = { 2205, 44100, 16, 1, samples};

    return LoadSoundFromWave(wave);
}

void ResetObstacles(int beats[]){
    int beat = 4;

    for(int i = 0; i < TOTAL; i++){
        beats[i] = beat;
        beat += GetRandomValue(3, 5) * 0.25f;
    }
}
int main(void){
 
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Before the Sound");
    SetTargetFPS(60);
    InitAudioDevice();
    Sound click = CreateClick();

    bool haveMusic = FileExists("assets/music.wav");

    Music music = LoadMusicStream("assets/music.wav");
    music.looping = true;
    PlayMusicStream(music);

    const float beatDuration = 60.0f / BPM;
    const float midJump = 0.2f;
    float speedY = 0;
    int obstacles[TOTAL];
    ResetObstacles(obstacles);
    const float gravity = 2500;
    const float forceJump = -500;
    bool onFloor = true;
    float y = FLOOR - SIZE;
    float time = 0;
    float dead = false;


    float lenght = GetMusicTimeLength(music);
    float lastPlayed = 0;
    int loops = 0;

    while (!WindowShouldClose()){

        float deltaTime = GetFrameTime();
        UpdateMusicStream(music);

        float played = GetMusicTimePlayed(music);
        if(played < lastPlayed - 1.0f){
            loops++;
        }
        lastPlayed = played;

        time = loops * lenght + played;

        if(dead && IsKeyPressed(KEY_F)){
            dead = false;
            time = 0;
            speedY = 0;
            loops = 0;
            lastPlayed = 0;
            y = FLOOR - SIZE;
            onFloor = true;
            ResetObstacles(obstacles);
            PlayMusicStream(music);
        }

        
        if(!dead){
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
        }
        

        
        float position = time / beatDuration;
        float fraction = position - (int)position;

        BeginDrawing();
            ClearBackground((Color){20, 25, 35, 255});

            Color colorFloor = (fraction < 0.2f) ? PURPLE : BLACK;
            DrawRectangle(0, FLOOR, SCREEN_WIDTH, SCREEN_HEIGHT - FLOOR, colorFloor);

            Rectangle player = { PLAYER_X, y, SIZE, SIZE};

            for(int i = 0; i < TOTAL; i++){
                float x = PLAYER_X + (SIZE - 20) / 2.0f + (obstacles[i] * beatDuration - time) * SPEED;
                
                if(x < -20){
                    int last = 0;
                    for(int j = 0; j < TOTAL; j++){
                        if(obstacles[j] > last) last = obstacles[j];
                    }

                    obstacles[i] = last + GetRandomValue(2, 5) * 0.5f;
                    continue;
                }

                Rectangle obstacles = { x, FLOOR - 20, 20, 20};

                if(!dead && CheckCollisionRecs(player, obstacles)){
                    dead = true;
                    StopMusicStream(music);
                }

                if(x < SCREEN_WIDTH) DrawRectangleRec(obstacles, ORANGE);

            }

            // DrawRectangle(PLAYER_X, (int)y, SIZE, SIZE, SKYBLUE);
            DrawRectangleRec(player, SKYBLUE);

            if(dead){
                DrawText("u lose, press [F] to re", 250, 180, 25, WHITE);
            }
        
        EndDrawing();
    }

    if(haveMusic) UnloadMusicStream(music);
    UnloadSound(click);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}
