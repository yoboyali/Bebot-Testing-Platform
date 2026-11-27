//
// Created by Ali Hamdy on 27/11/2026.
//

#ifndef LOADENVIRNOMENT_H
#define LOADENVIRNOMENT_H
#include "raylib.h"


class LoadEnvirnoment {

const int height = 1080;
const int width = 1920;
Camera3D camera = {0.0};
Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };
void SetCameraPos();
void DrawModel();

public:
    LoadEnvirnoment();
    ~LoadEnvirnoment();
    void render();
};



#endif //LOADENVIRNOMENT_H
