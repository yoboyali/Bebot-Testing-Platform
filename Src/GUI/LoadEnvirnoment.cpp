
#include "LoadEnvirnoment.h"

void LoadEnvirnoment::SetCameraPos()
{
    camera = { 0 };

    camera.position = { 0.0f, 10.0f, 10.0f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void LoadEnvirnoment::DrawModel()
{
    DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
    DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);
    DrawGrid(10, 1.0f);
}

LoadEnvirnoment::LoadEnvirnoment()
{
    InitWindow(width, height, "Bebot Test");

    SetCameraPos();

    SetTargetFPS(60);
}

LoadEnvirnoment::~LoadEnvirnoment()
{
    CloseWindow();
}

void LoadEnvirnoment::render()
{
    BeginDrawing();

    ClearBackground(BLACK);

    BeginMode3D(camera);

    DrawModel();

    EndMode3D();

    EndDrawing();
}
