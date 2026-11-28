
#include "LoadEnvirnoment.h"

#include <random>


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
    bebot.HeadPosition = {0.0f , 0.7f , -0.16f};
}

void LoadEnvirnoment::LoadObjects()
{
    for (int i = 0 ; i < Object_Paths.size() ; i++) {
        Object obj;
        std::cout<<"Loading Object: "<<i<<std::endl;
        Vector3 Position = RandomNum();
        Model model = LoadModel(Object_Paths[i]);
        ClampModelSize(&model);
        obj.Add(Position , model , GetMeshBoundingBox(model.meshes[0]));
        Objects.push_back(obj);
    }


}

void LoadEnvirnoment::Draw_Model()
{
    if (bebot.Head.meshCount > 0)
        DrawModel(bebot.Head, bebot.HeadPosition, 5.0f, RAYWHITE);

    if (bebot.Body.meshCount > 0)
        DrawModel(bebot.Body, bebot.BodyPosition, 5.0f, RAYWHITE);

    DrawGrid(10, 1.0f);
}

void LoadEnvirnoment::Draw_ImGui_Window()
{
    ImGui::Text("Hello Bebot");
    if (ImGui::Button("Spawn Object")){SpawnObject();}

}

void LoadEnvirnoment::UpdateCamera()
{
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 delta = GetMouseDelta();
        yaw   -= delta.x * rotateSpeed;
        pitch += delta.y * rotateSpeed;
        pitch = std::clamp(pitch, -maxPitch, maxPitch);
    }

    float wheel = GetMouseWheelMove();
    if (wheel != 0.0f) {
        distance -= wheel * zoomSpeed;
        distance = std::clamp(distance, 2.0f, 20.0f);
    }

    Vector3 offset = {
        distance * std::cos(pitch) * std::sin(yaw),
        distance * std::sin(pitch),
        distance * std::cos(pitch) * std::cos(yaw)
    };

    camera.target = bebot.BodyPosition;
    camera.position = Vector3Add(bebot.BodyPosition, offset);
}

void LoadEnvirnoment::SpawnObject()
{
    int Random = rand() % 9;
    SpawnedObjects.push_back(Random);
}

void LoadEnvirnoment::DrawObjects()
{
    for (int i = 0 ; i < SpawnedObjects.size() ; i++) {
        int index = SpawnedObjects[i];
        DrawModel(Objects[index].model , Objects[index].Position , 1.0f , RAYWHITE);
    }
}

void LoadEnvirnoment::ClampModelSize(Model *model)
{
    BoundingBox bounds = GetModelBoundingBox(*model);

    float width  = bounds.max.x - bounds.min.x;
    float height = bounds.max.y - bounds.min.y;
    float depth  = bounds.max.z - bounds.min.z;

    float currentMax = fmaxf(width, fmaxf(height, depth));

    if (currentMax > maxSize && currentMax > 0.0f) {
        float scaleFactor = maxSize / currentMax;

        model->transform = MatrixMultiply(model->transform, MatrixScale(scaleFactor, scaleFactor, scaleFactor));
    }
}

Vector3 LoadEnvirnoment::RandomNum()
{
   static std::random_device rd;
   static std::mt19937 gen(rd());
   static std::uniform_real_distribution<float> dist(-1.0f , 1.0f);

    return {dist(gen) , dist(gen) , dist(gen)};

}

LoadEnvirnoment::LoadEnvirnoment()
{
    InitWindow(width, height, "Bebot Test");

    rlImGuiBeginInitImGui();

    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();

    ImFontConfig cfg;
    cfg.SizePixels = 13.0f;
    io.Fonts->AddFontDefaultVector(&cfg);

    rlImGuiEndInitImGui();

    LoadModels();
    LoadObjects();
    SetCameraPos();
    SetTargetFPS(120);
}

LoadEnvirnoment::~LoadEnvirnoment()
{
    UnloadModel(bebot.Head);
    UnloadModel(bebot.Body);
    for (size_t i = 0 ; i < Objects.size() ; i++) {
        UnloadModel(Objects[i].model);
    }
    rlImGuiShutdown();
    CloseWindow();

}

bool LoadEnvirnoment::render()
{
    BeginDrawing();

    ClearBackground(DARKGRAY);

    rlImGuiBegin();

    BeginMode3D(camera);

    UpdateCamera();
    Draw_Model();
    DrawObjects();
    EndMode3D();

    DrawFPS(10, 10);
    Draw_ImGui_Window();

    rlImGuiEnd();

    EndDrawing();

    return !WindowShouldClose();
}
