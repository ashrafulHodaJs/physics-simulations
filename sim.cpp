#include "raylib.h"
#include <math.h>

float degToRad(float degrees) {
    return degrees * (M_PI / 180.0f);
}

int main(void) {
    const int HEIGHT = 720;
    const int WIDTH = 1080;
    const int RADIUS_BALL = 15;
    const float ANGLE_PROJECTION = 30.0f;
    const float GRAVITY = 9.8f;
    const float SPEED_PROJECTION = 110.0f;  

    Vector2 ballStart = { 0, (float)HEIGHT - RADIUS_BALL };
    Vector2 ballPos = ballStart;

    InitWindow(WIDTH, HEIGHT, "Projectile Motion Simulation");
    SetTargetFPS(100);

    float t = 0.0f;
    float Ux = SPEED_PROJECTION * cosf(degToRad(ANGLE_PROJECTION));
    float Uy = SPEED_PROJECTION * sinf(degToRad(ANGLE_PROJECTION));

    while (!WindowShouldClose()) {
        t += GetFrameTime();  // increase time (seconds)

        // Compute new absolute position 
        ballPos.x = ballStart.x + Ux * t;
        ballPos.y = ballStart.y - (Uy * t - 0.5f * GRAVITY * t * t);

        // Stop if it hits the ground
        if (ballPos.y > HEIGHT - RADIUS_BALL) {
            ballPos.y = HEIGHT - RADIUS_BALL;
        }

        BeginDrawing();
        ClearBackground(WHITE);
        DrawText("Projectile Motion Simulation", 20, 20, 20, GRAY);
        DrawCircleV(ballPos, RADIUS_BALL, RED);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
