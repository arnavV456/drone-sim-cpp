#include "raylib.h"
#include "raymath.h"

const float DT = 1.0f / 240;     // one small step in time
const float GRAVITY = 9.81f;

Vector3 position = {0, 3, 0};    // three metres up
Vector3 velocity = {0, 0, 0};

struct Motor {
    Vector3 place;
    float strength;
    float thrust;
};

Motor motors[4] = {
    {{ 0.16f, 0,  0.16f}, 1.00f, GRAVITY / 4},
    {{-0.16f, 0,  0.16f}, 1.00f, GRAVITY / 4},
    {{-0.16f, 0, -0.16f}, 1.00f, GRAVITY / 4},
    {{ 0.16f, 0, -0.16f}, 1.00f, GRAVITY / 4},
};

void physics() {
    Vector3 force = {0, 0, 0};
    for (Motor &m : motors) {
        Vector3 lift = {0, m.thrust * m.strength, 0};
        force += lift;
    }
    force.y -= GRAVITY;          // it weighs one kilo

    velocity += force * DT;
    position += velocity * DT;
    if (position.y < 0) {
        position.y = 0;
        velocity = {0, 0, 0};
    }
}

int main() {
    InitWindow(1280, 720, "My drone");
    SetTargetFPS(60);
    Camera3D camera = {{0, 0, 0}, {0, 0, 0}, {0, 1, 0}, 35};

    while (!WindowShouldClose()) {
        if (GetTime() > 2)
            for (int i = 0; i < 4; i++) {
                physics();
            }

        camera.target = position;
        camera.position = {position.x, 3.8f, position.z - 2};
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);
        DrawGrid(100, 1);
        DrawCube(position, 0.12f, 0.06f, 0.12f, BLACK);
        for (Motor &m : motors) {
            Vector3 end = position + m.place;
            DrawCylinderEx(position, end, 0.015f, 0.015f, 8, DARKGRAY);
            DrawSphere(end, 0.04f, m.place.z > 0 ? RED : DARKGRAY);
        }
        EndMode3D();
        DrawText(TextFormat("%.2f m", position.y), 30, 30, 50, BLACK);
        EndDrawing();
    }
}
