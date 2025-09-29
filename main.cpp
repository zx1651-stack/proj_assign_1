/**
* Author: Zirui Xu
* Assignment: Simple 2D Scene
* Date due: 2025-09-27, 11:59pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
* cs3113.cpp and cs3113.h is from exercise 2 sample code
**/

#include "CS3113/cs3113.h"
#include <math.h>

constexpr int   SCREEN_WIDTH  = 1600 / 2,
                SCREEN_HEIGHT = 900 / 2,
                FPS           = 60;

constexpr char BG_COLOUR[] = "#000000";
constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

// sun: scaling
constexpr float BASE_SIZE_1 = 70.0f;
constexpr float MAX_AMP_1 = 10.0f;
constexpr float PULSE_RATE = 2.0f;

// orbit
constexpr float ORBIT_RADIUS = 140.0f;
constexpr float ORBIT_SPEED = 3.0f;

// p1: rot
constexpr float SIZE_2 = 50.0f;
// p2: rot & rev
constexpr float SIZE_3 = 50.0f;
constexpr float SPIN_SPEED_3_DEG = 90.0f;

// texture
constexpr char TEX_SUN_FP[] = "assets/sun.png";
constexpr char TEX_PLANET_A_FP[] = "assets/planet_a.png";
constexpr char TEX_PLANET_B_FP[] = "assets/planet_b.png";

AppStatus gAppStatus = RUNNING;


// delta time
float gPrevTicks = 0.0f;

// sun
Texture2D gTexSun;
float gPulseTime = 0.0f;
Vector2 gPos1 = ORIGIN;
Vector2 gScale1 = { BASE_SIZE_1, BASE_SIZE_1 };

// p1
Texture2D gTexPlanetA;
float gAngleA = 0.0f;
Vector2 gPosA = ORIGIN;

// p2
Texture2D gTexPlanetB;
float gAngleB = 0.0f;
float gSpinB_Deg = 0.0f;
Vector2 gPosB = ORIGIN;

void initialise();
void processInput();
void update();
void render();
void shutdown();

void initialise() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "proj_assign_1");
    SetTargetFPS(FPS);
    gTexSun = LoadTexture(TEX_SUN_FP);
    gTexPlanetA = LoadTexture(TEX_PLANET_A_FP);
    gTexPlanetB = LoadTexture(TEX_PLANET_B_FP);
    gAngleA = +PI / 2.0f;
    gAngleB = -PI / 2.0f;
}

void processInput() {
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() {
    // delta time
    float ticks = (float)GetTime();
    float dt = ticks - gPrevTicks;
    gPrevTicks = ticks;

    // sun
    gPulseTime += PULSE_RATE * dt;
    float s = BASE_SIZE_1 + MAX_AMP_1 * cosf(gPulseTime);
    gScale1 = { s, s };

    // p1
    gAngleA += ORBIT_SPEED * dt;
    gPosA.x = ORIGIN.x + ORBIT_RADIUS * cosf(gAngleA);
    gPosA.y = ORIGIN.y + ORBIT_RADIUS * sinf(gAngleA);

    // p2
    gAngleB += ORBIT_SPEED * dt;
    gSpinB_Deg += SPIN_SPEED_3_DEG * dt;
    gPosB.x = ORIGIN.x + ORBIT_RADIUS * cosf(gAngleB);
    gPosB.y = ORIGIN.y + ORBIT_RADIUS * sinf(gAngleB);
}

void render() {
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    // p0
    Rectangle src1 = { 0, 0, (float)gTexSun.width, (float)gTexSun.height };
    Rectangle dst1 = { gPos1.x, gPos1.y, gScale1.x, gScale1.y };
    Vector2 o1 = { gScale1.x / 2.0f, gScale1.y / 2.0f };
    DrawTexturePro(gTexSun, src1, dst1, o1, 0.0f, WHITE);

    // p1
    Rectangle srcA = { 0, 0, (float)gTexPlanetA.width, (float)gTexPlanetA.height };
    Rectangle dstA = { gPosA.x, gPosA.y, SIZE_2, SIZE_2 };
    Vector2 oA = { SIZE_2 / 2.0f, SIZE_2 / 2.0f };
    DrawTexturePro(gTexPlanetA, srcA, dstA, oA, 0.0f, WHITE);

    // p2
    Rectangle srcB = { 0, 0, (float)gTexPlanetB.width, (float)gTexPlanetB.height };
    Rectangle dstB = { gPosB.x, gPosB.y, SIZE_3, SIZE_3 };
    Vector2 oB = { SIZE_3 / 2.0f, SIZE_3 / 2.0f };
    DrawTexturePro(gTexPlanetB, srcB, dstB, oB, gSpinB_Deg, WHITE);

    EndDrawing();
}

void shutdown() { CloseWindow(); }

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();
    return 0;
}
