#include "raylib.h"
#include "raymath.h"

const float DT = 1.0f / 240;     // one small step in time
const float GRAVITY = 9.81f;

Vector3 position = {0, 3, 0};    // three metres up
Vector3 velocity = {0, 0, 0};
Quaternion rotation = {0, 0, 0, 1};   // which way it points
Vector3 turning = {0, 0, 0};          // how fast it turns
float battery = 1;
float errorSum = 0;
float leanX = 0, leanZ = 0;

float target = 3;
float height = 3, speed = 0;      // what the drone thinks
float accel = GRAVITY;            // what the accelerometer says
bool broken = false;              // the barometer
float bias = 0;                   // how wrong the accelerometer is
float P[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};    // how unsure we are

float noise(float most) {
    return GetRandomValue(-1000, 1000) / 1000.0f * most;
}

float barometer() {
    return position.y + noise(0.6f);
}

void correct() {
    float wrong = barometer() - height;
    float total = P[0][0] + 0.12f;    // us + the barometer
    float trust[3] = {P[0][0] / total, P[1][0] / total, P[2][0] / total};

    height += trust[0] * wrong;
    speed += trust[1] * wrong;
    bias += trust[2] * wrong;
    for (int i = 2; i >= 0; i--)
        for (int j = 2; j >= 0; j--)
            P[i][j] -= trust[i] * P[0][j];
}

void predict() {
    speed += (accel - bias - GRAVITY) * DT;
    height += speed * DT;

    for (int i = 0; i < 3; i++) {
        P[0][i] += P[1][i] * DT;
        P[1][i] -= P[2][i] * DT;
    }
    for (int i = 0; i < 3; i++) {
        P[i][0] += P[i][1] * DT;
        P[i][1] -= P[i][2] * DT;
    }
    P[1][1] += 0.08f * DT * DT;    // accelerometer noise
}

struct Motor {
    Vector3 place;
    float strength;
    float thrust;
};

Motor motors[4] = {
    {{ 0.16f, 0,  0.16f}, 1.00f, GRAVITY / 4},
    {{-0.16f, 0,  0.16f}, 0.98f, GRAVITY / 4},
    {{-0.16f, 0, -0.16f}, 1.01f, GRAVITY / 4},
    {{ 0.16f, 0, -0.16f}, 0.99f, GRAVITY / 4},
};

void balance() {
    // which way is up, seen from the drone?
    Vector3 up = Vector3RotateByQuaternion({0, 1, 0}, QuaternionInvert(rotation));

    float fixX =  6 * (up.z + leanX) - 1.1f * turning.x;
    float fixZ = -6 * (up.x - leanZ) - 1.1f * turning.z;
    float error = target - height;
    errorSum += error * DT;
    float push = GRAVITY + 6 * error + 3 * errorSum - 5 * speed;

    for (Motor &m : motors) {
        float want = push / 4 - m.place.z * fixX + m.place.x * fixZ;
        want = Clamp(want, 0, 6);
        m.thrust += (want - m.thrust) * DT / 0.05f;   // motors need time
    }
}

void physics() {
    Vector3 force = {0, 0, 0};
    Vector3 torque = {0, 0, 0};
    for (Motor &m : motors) {
        Vector3 lift = {0, m.thrust * m.strength * battery, 0};
        force += lift;
        torque += Vector3CrossProduct(m.place, lift);
    }
    force = Vector3RotateByQuaternion(force, rotation);
    force.y -= GRAVITY;          // it weighs one kilo
    force -= velocity * 0.3f;    // air
    accel = force.y + GRAVITY + 0.2f + noise(0.5f);

    velocity += force * DT;
    position += velocity * DT;
    turning += torque / 0.01f * DT;
    Quaternion turn = QuaternionFromEuler(turning.x * DT, 0, turning.z * DT);
    rotation = QuaternionNormalize(QuaternionMultiply(rotation, turn));
    if (position.y < 0) {
        position.y = 0;
        velocity = turning = Vector3{0, 0, 0};
    }
}

int main() {
    InitWindow(1280, 720, "My drone");
    SetTargetFPS(60);
    Camera3D camera = {{0, 0, 0}, {0, 0, 0}, {0, 1, 0}, 35};

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) turning.x += 15;    // kick it
        if (IsKeyPressed(KEY_B)) broken = true;
        if (IsKeyPressed(KEY_T)) target = 5;             // go up
        leanX = 0.3f * (IsKeyDown(KEY_UP) - IsKeyDown(KEY_DOWN));
        leanZ = 0.3f * (IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT));
        if (!broken) correct();
        if (GetTime() > 2)
            for (int i = 0; i < 4; i++) {
                balance();
                physics();
                predict();
            }

        float middle = (position.y + 3) / 2;
        camera.target = {position.x, middle, position.z};
        camera.position = {position.x, middle + 0.5f, position.z - 7};
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);
        DrawGrid(100, 1);
        DrawCube(position, 0.12f, 0.06f, 0.12f, BLACK);
        for (Motor &m : motors) {
            Vector3 end = position + Vector3RotateByQuaternion(m.place, rotation);
            DrawCylinderEx(position, end, 0.015f, 0.015f, 8, DARKGRAY);
            DrawSphere(end, 0.04f, m.place.z > 0 ? RED : DARKGRAY);
        }
        Vector3 ghost = {position.x, height, position.z};
        DrawCube(ghost, 0.6f, 0.1f, 0.6f, Fade(BLUE, 0.4f));
        for (int y = 0; y < 10; y++)    // a mark every metre
            DrawCube({position.x - 1, 1.0f * y, position.z}, 0.5f, 0.03f, 0.03f, GRAY);
        EndMode3D();
        DrawText(TextFormat("%.2f m", position.y), 30, 30, 50, BLACK);
        DrawText(TextFormat("it thinks %.2f m", height), 30, 90, 50, BLUE);
        DrawText(TextFormat("bias %.2f", bias), 30, 150, 50, BLUE);
        EndDrawing();
    }
}
