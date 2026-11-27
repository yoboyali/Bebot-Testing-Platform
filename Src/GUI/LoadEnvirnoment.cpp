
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



void LoadEnvirnoment::LoadModels()
{
    TraceLog(LOG_INFO, "Loading Bebot Body...");

    bebot.Body = LoadModel(
        "/Users/alihamdy/Bebot Testing Platform/Models/Bebot/Body.obj"
    );


    bebot.Head = LoadModel(
        "/Users/alihamdy/Bebot Testing Platform/Models/Bebot/Head.obj"
    );

    if (bebot.Body.meshCount > 0)
        bebot.Body_Bounding_Box = GetMeshBoundingBox(bebot.Body.meshes[0]);

    if (bebot.Head.meshCount > 0)
        bebot.Head_Bounding_Box = GetMeshBoundingBox(bebot.Head.meshes[0]);

    bebot.BodyPosition = {0.0f , 0.0f , 0.0f};
    bebot.HeadPosition = {0.0f , 0.7f , -0.18f};
}



void LoadEnvirnoment::Draw_Model()
{
    if (bebot.Head.meshCount > 0)
        DrawModel(bebot.Head, bebot.HeadPosition, 5.0f, WHITE);

    if (bebot.Body.meshCount > 0)
        DrawModel(bebot.Body, bebot.BodyPosition, 5.0f, WHITE);

    DrawGrid(10, 1.0f);
}

LoadEnvirnoment::LoadEnvirnoment()
{
    InitWindow(width, height, "Bebot Test");
    LoadModels();

    SetCameraPos();

    SetTargetFPS(120);
}

LoadEnvirnoment::~LoadEnvirnoment()
{
    UnloadModel(bebot.Head);
    UnloadModel(bebot.Body);
    CloseWindow();

}

bool LoadEnvirnoment::render()
{
    BeginDrawing();
    HideCursor();

    ClearBackground(BLACK);

    BeginMode3D(camera);
    UpdateCamera(&camera , CAMERA_FREE);

    Draw_Model();

    EndMode3D();
    DrawFPS(10 , 10);
    EndDrawing();

    return !WindowShouldClose();
}
