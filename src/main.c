#include "../include/raylib.h"

#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 450
#define FLOOR 350
#define SIZE 40
#define PLAYER_X 100
#define BPM 120.0f
#define SPEED 400.0f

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

int main(void){
 
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Before the Sound");
    SetTargetFPS(60);
    InitAudioDevice();
    Sound click = CreateClick();

    bool haveMusic = FileExists("");

    Music music = {0};

    if(haveMusic){
        music = LoadMusicStream("");
        music.looping = false;
        PlayMusicStream(music);
    }

    const float beatDuration = 60.0f / BPM;
    const float midJump = 0.2f;

    int lastBeat = -1;
    float clock = 0;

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
        clock += deltaTime;


        if(haveMusic){
            UpdateMusicStream(music);

            float playing = GetMusicTimePlayed(music);
            if(IsMusicStreamPlaying(music) && fabsf(playing - clock) > 0.05f){
                clock = playing;
            }
        }

        if(IsKeyPressed(KEY_F)){
            clock = 0;
            lastBeat = -1;
            if(haveMusic){
                StopMusicStream(music);
                PlayMusicStream(music);
            }
        }

        time = clock - DELAY;

        int beat = (int)(time / beatDuration);

        if(!haveMusic && time >= 0 && beat > lastBeat){
            PlaySound(click);
            lastBeat = beat;
        }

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

    if(haveMusic) UnloadMusicStream(music);
    UnloadSound(click);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}
