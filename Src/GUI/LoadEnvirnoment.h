//
// Created by Ali Hamdy on 27/11/2026.
//

#ifndef LOADENVIRNOMENT_H
#define LOADENVIRNOMENT_H
#include "raylib.h"
#include "raymath.h"
#include <cmath>
#include <algorithm>
#include "imgui.h"
#include "rlImGui.h"
#include <vector>
#include <iostream>



class LoadEnvirnoment {

const int height = 1080;
const int width = 1920;

    struct Bebot
    {
        Vector3 HeadPosition;
        Vector3 BodyPosition;

        Model Head;
        Model Body;

        BoundingBox Head_Bounding_Box;
        BoundingBox Body_Bounding_Box;

    };
    struct Object
    {
        Vector3 Position;

        Model model;

        BoundingBox box;

        void Add(Vector3 x , Model y , BoundingBox z)
        {
            Position = x;
            model = y;
            box = z;

        }
    };
std::vector<Object> Objects;
Camera3D camera = {0.0};
Bebot bebot;

void SetCameraPos();
void LoadModels();
void LoadObjects();
void Draw_Model();
void Draw_ImGui_Window();
void UpdateCamera();
void SpawnObject();
void DrawObjects();
void ClampModelSize(Model *model);
Vector3 RandomNum();
std::vector<int> SpawnedObjects;

const float rotateSpeed = 0.005f;
const float zoomSpeed = 1.0f;
const float maxPitch = 89.0f * DEG2RAD;
const float maxSize = 2.5;

float distance = 10.0f;
float yaw = 45.0f * DEG2RAD;
float pitch = 25.0f * DEG2RAD;

static inline const std::vector<char *>  Object_Paths = {
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/tie/CRAVATE.obj",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/book/livreJava.obj",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/banana/scene.gltf",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/boat/scene.gltf",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/clock/scene.gltf",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/cup/Cup.obj",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/spoon/scene.gltf",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/airplane/CRJ-900.obj",
    "/Users/alihamdy/Bebot Testing Platform/Models/Objects/ball/Ball.obj",

};

public:
    LoadEnvirnoment();
    ~LoadEnvirnoment();
    bool render();
};



#endif //LOADENVIRNOMENT_H
