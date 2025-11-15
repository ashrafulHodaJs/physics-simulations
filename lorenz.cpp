#include "raylib.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#define MAX_TRAIL_SIZE 10000

int main(void) {
    const int HEIGHT = 720;
    const int WIDTH = 1080;

    Camera3D camera = {0};
    camera.position = (Vector3){30.0f, 30.0f, 30.0f};
    camera.target   = (Vector3){0.0f, 0.0f, 0.0f};
    camera.up       = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy     = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float x = 1.0f;
    float y = 1.0f;
    float z = 1.0f;

    float sigma = 10.0f;
    float rho   = 28.0f;
    float beta  = 8.0f/3.0f;

    InitWindow(WIDTH, HEIGHT, "Lorenz Attractor Simulation");
    SetTargetFPS(120);

    Vector3 *trail = (Vector3*) malloc(MAX_TRAIL_SIZE * sizeof(Vector3));
    int writeIndex = 0;
    int trailCount = 0; // number of valid points in trail

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // Lorenz equations
        float dx = sigma * (y - x);
        float dy = x * (rho - z) - y;
        float dz = x * y - beta * z;

        x += dx * dt;
        y += dy * dt;
        z += dz * dt;

        // write to the ring-buffer
        trail[writeIndex] = (Vector3){x, y, z};
        writeIndex = (writeIndex + 1) % MAX_TRAIL_SIZE;
        if (trailCount < MAX_TRAIL_SIZE) trailCount++;

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);

        DrawSphere((Vector3){x, y, z}, 0.2f, RED);

        // Draw the trajectory
        int oldestIndex = (writeIndex - trailCount + MAX_TRAIL_SIZE) % MAX_TRAIL_SIZE;
        for (int i = 0; i < trailCount - 1; i++) {
            int curr = (oldestIndex + i) % MAX_TRAIL_SIZE;
            int next = (oldestIndex + i + 1) % MAX_TRAIL_SIZE;
            DrawLine3D(trail[curr], trail[next], BLUE);
        }

        char indexStr[64];
        sprintf(indexStr, "Trail Points: %d", trailCount);
        DrawText(indexStr, 20, 40, 20, RED);

        EndMode3D();
        EndDrawing();
    }

    free(trail);
    CloseWindow();
    return 0;
}
