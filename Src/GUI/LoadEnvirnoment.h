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
#include "GuiWindow.h"
#include <random>
#include <rlgl.h>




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
GuiWindow ImguiWindow;

void SetCameraPos();
void LoadModels();
void LoadObjects();
void Draw_Model();
void Draw_ImGui_Window();
void UpdateCamera();
void SpawnObject();
void DrawObjects();
void ClampModelSize(Model *model);

const float rotateSpeed = 0.005f;
const float zoomSpeed = 1.0f;
const float maxPitch = 89.0f * DEG2RAD;
const float maxSize = 2.5;

float distance = 10.0f;
float yaw = 45.0f * DEG2RAD;
float pitch = 25.0f * DEG2RAD;

EnvSettings env;

int ObjectNum = 0;
int rotation = 0;


static inline const std::vector<const char*> Object_Paths = {
    "../Models/Objects/apple/apple.obj",
    "../Models/Objects/potted plant/potted plant.obj",
    "../Models/Objects/fork/fork.obj",
    "../Models/Objects/sandwich/sandwich.obj",
    "../Models/Objects/cup/cup.obj",
    "../Models/Objects/donut/donut.obj",
    "../Models/Objects/sports ball/sports ball.glb",
    "../Models/Objects/vase/vase.obj",
    "../Models/Objects/mouse/mouse.obj",
    "../Models/Objects/bowl/bowl.obj",
    "../Models/Objects/wine glass/wine glass.obj",
    "../Models/Objects/book/book.gltf",
    "../Models/Objects/suitcase/suitcase.glb",
    "../Models/Objects/umbrella/umbrella.glb",
    "../Models/Objects/broccoli/broccoli.obj",
    "../Models/Objects/spoon/spoon.obj",
    "../Models/Objects/banana/banana.obj",
    "../Models/Objects/backpack/backpack.obj",
    "../Models/Objects/laptop/laptop.obj",
    "../Models/Objects/pizza/pizza.obj",
    "../Models/Objects/hot dog/hot dog.obj",
    "../Models/Objects/bottle/bottle.obj",
    "../Models/Objects/keyboard/keyboard.obj",
    "../Models/Objects/cake/cake.obj",
    "../Models/Objects/clock/clock.glb",
    "../Models/Objects/orange/orange.obj",
    "../Models/Objects/cell phone/cell phone.glb",
    "../Models/Objects/carrot/carrot.obj",
    "../Models/Objects/knife/knife.obj"
};

public:
    LoadEnvirnoment();
    ~LoadEnvirnoment();
    bool render();
};



#endif //LOADENVIRNOMENT_H
