#include <iostream>
#include "raylib.h"

#include "GUI/LoadEnvirnoment.h"
int main()
{
    LoadEnvirnoment GUI;
    bool WindowState = true;
    while (WindowState) {
        WindowState = GUI.render();
    }
    std::cout << "Hello, World!" << std::endl;
    return 0;
}

