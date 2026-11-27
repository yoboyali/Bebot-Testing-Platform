#include <iostream>
#include "raylib.h"
#include "GUI/LoadEnvirnoment.h"
int main()
{
    LoadEnvirnoment GUI;

    while (true) {
        GUI.render();
    }
    std::cout << "Hello, World!" << std::endl;
    return 0;
}