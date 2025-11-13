#include "raylib.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

float degToRad(float degrees) {
    return degrees * (M_PI / 180.0f);
}

int main(void) {
    const int HEIGHT = 720;
    const int WIDTH = 1080;
    const int RADIUS_BALL = 25;
    
    float t = 0.0f;
    float A = 100.0f;
    float w = 1.0f;

    Vector2 ballStart = { (float)WIDTH/2, (float)HEIGHT/2 };
    Vector2 ballPos = ballStart;

    InitWindow(WIDTH, HEIGHT, "SHM Simulation");
    SetTargetFPS(200);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        t += dt;

        ballPos.x = ballStart.x + A * sinf(w * t);
        float speed = abs(A*w*cosf(w*t));

        BeginDrawing();
        ClearBackground(WHITE);

        // display X value and speed
       char resPosString[64];
       int absPos = (int)ballPos.x-(int)ballStart.x;
       sprintf(resPosString, "Pos: %d", absPos);
       DrawText(resPosString, 20, 20, 20, RED);
       
       char resVelString[64];
       sprintf(resVelString, "Vel: %0.2f", speed);
       DrawText(resVelString,20, 40, 20, RED);

        DrawCircleV(ballPos, RADIUS_BALL, RED);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
