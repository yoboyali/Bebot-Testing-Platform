//
// Created by Ali Hamdy on 13/12/2026.
//

#ifndef IMGUIWINDOW_H
#define IMGUIWINDOW_H

#include "imgui.h"
#include "rlImGui.h"
#include <vector>
#include <string>
class GuiWindow {

    int RamLimit = 2;
    int CoreLimit = 2;
    bool ContainerRunning = false;
    struct ChatMessage { bool fromUser; std::string text; };

    std::vector<ChatMessage> history;
    void ApplyStyle();
public:
    void CreateImGuiWindow();


};



#endif //IMGUIWINDOW_H
