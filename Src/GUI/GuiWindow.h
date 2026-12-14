//
// Created by Ali Hamdy on 13/12/2026.
//

#ifndef IMGUIWINDOW_H
#define IMGUIWINDOW_H

#include "imgui.h"
#include "rlImGui.h"
#include <vector>
#include <string>

#include "EnvSettings.h"
#include "../Docker/DockerManager.h"

class GuiWindow {

    struct ChatMessage { bool fromUser; std::string text; };

    bool ContainerRunning = false;

    std::vector<ChatMessage> history;
    std::vector<ChatMessage> log;

    DockerManager Docker;


    void EnvironmentsTab(EnvSettings& env);
    void ContainerTab();
    void ApplyStyle();
    void StatsTab();

public:
    void CreateImGuiWindow(EnvSettings& env);
};



#endif //IMGUIWINDOW_H
