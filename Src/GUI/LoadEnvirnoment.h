//
// Created by Ali Hamdy on 27/11/2026.
//

#ifndef LOADENVIRNOMENT_H
#define LOADENVIRNOMENT_H
#include "raylib.h"
#include "raymath.h"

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

Camera3D camera = {0.0};
Bebot bebot;
void SetCameraPos();
void LoadModels();
void Draw_Model();

public:
    LoadEnvirnoment();
    ~LoadEnvirnoment();
    bool render();
};



#endif //LOADENVIRNOMENT_H
