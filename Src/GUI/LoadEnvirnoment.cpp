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
        "../Models/Bebot/Body.obj"
    );


    bebot.Head = LoadModel(
        "../Models/Bebot/Head.obj"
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
        Vector3 Position = {0.5f , 0.5f , 2.0f};
        Model model = LoadModel(Object_Paths[i]);
        ClampModelSize(&model);
        obj.Add(Position , model , GetMeshBoundingBox(model.meshes[0]));
        Objects.push_back(obj);
    }
}

void LoadEnvirnoment::Draw_Model()
{
    // HeadPosition was tuned at size 5, so scale the head's offset with the size
    const Vector3 offset = Vector3Subtract(bebot.HeadPosition, bebot.BodyPosition);
    const Vector3 head = Vector3Add(bebot.BodyPosition, Vector3Scale(offset, env.bebotSize / 5.0f));

    if (bebot.Head.meshCount > 0) DrawModel(bebot.Head, head, env.bebotSize, RAYWHITE);
    if (bebot.Body.meshCount > 0) DrawModel(bebot.Body, bebot.BodyPosition, env.bebotSize, RAYWHITE);

    DrawGrid(10, 1.0f);
}

void LoadEnvirnoment::Draw_ImGui_Window()
{
    ImguiWindow.CreateImGuiWindow(env);
}

void LoadEnvirnoment::UpdateCamera()
{
    const bool overGui = ImGui::GetIO().WantCaptureMouse;
    if (!overGui && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 delta = GetMouseDelta();
        yaw   -= delta.x * rotateSpeed;
        pitch += delta.y * rotateSpeed;
        pitch = std::clamp(pitch, -maxPitch, maxPitch);
    }

    float wheel = GetMouseWheelMove();
    if (!overGui && wheel != 0.0f) {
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
    const int count = static_cast<int>(Objects.size());
    if (count == 0) return;

    int next = ObjectNum;
    while (count > 1 && next == ObjectNum) next = GetRandomValue(0, count - 1);
    ObjectNum = next;

    env.rotation[0] = env.rotation[2] = 0.0f;
    env.rotation[1] = static_cast<float>(GetRandomValue(0, 359));
}

void LoadEnvirnoment::DrawObjects()
{
    if (ObjectNum < 0 || ObjectNum >= static_cast<int>(Objects.size())) return;

    const Object& obj = Objects[ObjectNum];
    const Vector3 axes[] = { {1, 0, 0}, {0, 1, 0}, {0, 0, 1} };

    rlPushMatrix();
    rlTranslatef(obj.Position.x, obj.Position.y, obj.Position.z);
    for (int i = 0; i < 3; ++i)
        rlRotatef(env.rotation[i], axes[i].x, axes[i].y, axes[i].z);
    DrawModel(obj.model, { 0, 0, 0 }, env.objectSize, RAYWHITE);
    rlPopMatrix();
}

void LoadEnvirnoment::ClampModelSize(Model *model)
{
    BoundingBox bounds = GetModelBoundingBox(*model);

    float width  = bounds.max.x - bounds.min.x;
    float height = bounds.max.y - bounds.min.y;
    float depth  = bounds.max.z - bounds.min.z;

    float currentMax = fmaxf(width, fmaxf(height, depth));

    if (currentMax > maxSize && currentMax > 0.0f) {
        float scaleFactor = (maxSize / currentMax) * 0.5;

        model->transform = MatrixMultiply(model->transform, MatrixScale(scaleFactor, scaleFactor, scaleFactor));
    }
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

    if (env.spawnRequested) { SpawnObject(); env.spawnRequested = false; }
    ClearBackground(ColorFromNormalized({ env.background[0], env.background[1], env.background[2], 1.0f }));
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
