//
// Created by Ali Hamdy on 13/12/2026.
//

#include "GuiWindow.h"

void GuiWindow::ApplyStyle()
{
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.FrameRounding = style.ChildRounding = style.GrabRounding = style.TabRounding = 6.0f;
    style.FramePadding = ImVec2(10, 6);
    style.ItemSpacing = ImVec2(8, 8);
}

void GuiWindow::DrawDockerTab()
{
    static char textBuffer[256] = "";
    static bool scrollToBottom = false;
    static bool refocus = false;
    const ImVec4 green(0.15f, 0.55f, 0.25f, 1.0f);
    const ImVec4 red(0.70f, 0.20f, 0.20f, 1.0f);
    const ImVec4 yellow(0.9f , 0.81f , 0.2f , 1.0f);

    log.push_back({false , "hi"});

    if (!ImGui::BeginTabBar("My Tab Bar")) return;

    if (ImGui::BeginTabItem("Container")) {
        ImGui::SeparatorText("Resources");
        ImGui::BeginDisabled(ContainerRunning);
        ImGui::SliderInt("RAM Limit", &Docker.RamLimit, 1, 6, "%d GB");
        ImGui::SliderInt("Core Limit", &Docker.CoreLimit, 1, 6, "%d cores");
        ImGui::EndDisabled();

        ImGui::SeparatorText("Actions");
        if (ImGui::Button("Build Image" )) {Docker.PerformAction(Docker.Build);}
        ImGui::SameLine();

        const bool running = ContainerRunning;   // stays fixed even if clicked
        const ImVec4 base = running ? red : green;
        const ImGuiCol ids[] = { ImGuiCol_Button, ImGuiCol_ButtonHovered, ImGuiCol_ButtonActive };
        const float shade[] = { 1.0f, 1.25f, 0.8f };
        for (int i = 0; i < 3; ++i)
            ImGui::PushStyleColor(ids[i], ImVec4(base.x * shade[i], base.y * shade[i], base.z * shade[i], 1.0f));
        if (ImGui::Button(running ? "Stop###Toggle" : "Start###Toggle")) {
            ContainerRunning = !running;
            running ? Docker.PerformAction(Docker.Stop) : Docker.PerformAction(Docker.Start);
        }
        ImGui::PopStyleColor(3);

        ImGui::Text("Status:");
        ImGui::SameLine();
        ImGui::TextColored(ContainerRunning ? green : red, ContainerRunning ? "Running" : "Stopped");

        ImGui::SeparatorText("Chat");
        const float footer = ImGui::GetFrameHeightWithSpacing();
        if (ImGui::BeginChild("History", ImVec2(0, -footer), ImGuiChildFlags_Borders)) {
            for (const ChatMessage& msg : history) {
                ImGui::PushStyleColor(ImGuiCol_Text, msg.fromUser ? ImVec4(0.45f, 0.75f, 1.0f, 1.0f)
                                                                  : ImVec4(0.80f, 0.80f, 0.80f, 1.0f));
                ImGui::TextWrapped("%s: %s", msg.fromUser ? "You" : "Echo", msg.text.c_str());
                ImGui::PopStyleColor();
            }
            if (scrollToBottom || ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
                ImGui::SetScrollHereY(1.0f);
            scrollToBottom = false;
        }
        ImGui::EndChild();

        if (refocus) { ImGui::SetKeyboardFocusHere(); refocus = false; }
        ImGui::SetNextItemWidth(-140.0f);
        bool send = ImGui::InputTextWithHint("##Chat", "Type a message...", textBuffer,
                                             IM_ARRAYSIZE(textBuffer), ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        send |= ImGui::Button("Send");
        ImGui::SameLine();
        if (ImGui::Button("Clear")) history.clear();

        if (send) {
            if (textBuffer[0] != '\0') {
                for (bool fromUser : { true, false })   //message, then the echo
                    history.push_back({ fromUser, textBuffer });
                textBuffer[0] = '\0';
                scrollToBottom = true;
            }
            refocus = true;
        }
        ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem("Stats")) {

        ImGui::SeparatorText("Log");
        const float footer = ImGui::GetFrameHeightWithSpacing();
        if (ImGui::BeginChild("History", ImVec2(0, -footer), ImGuiChildFlags_Borders)) {
            for (const ChatMessage& msg : log) {
                ImGui::PushStyleColor(ImGuiCol_Text, yellow);
                ImGui::TextWrapped("%s", msg.text.c_str());
                ImGui::PopStyleColor();
                log.pop_back();
            }
            if (scrollToBottom || ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
                ImGui::SetScrollHereY(1.0f);
            scrollToBottom = false;
        }
        ImGui::EndChild();
        ImGui::EndTabItem();
    }
    ImGui::EndTabBar();

}

void GuiWindow::CreateImGuiWindow(EnvSettings& env)
{
    static float bg[4] = {0.0 , 0.0 , 0.0 , 1.0};
    if (!ImGui::BeginTabBar("")) return;

    if (ImGui::BeginTabItem("Environment")) {
        ImGui::SeparatorText("Background");
        ImGui::SetNextItemWidth(200.0f);
        ImGui::ColorPicker3("##Background", env.background,
            ImGuiColorEditFlags_PickerHueWheel | ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoInputs);

        ImGui::SeparatorText("Objects");
        if (ImGui::Button("Spawn Object")) env.spawnRequested = true;

        const char* labels[] = { "Rotate X", "Rotate Y", "Rotate Z" };
        for (int i = 0; i < 3; ++i)
            ImGui::SliderFloat(labels[i], &env.rotation[i], 0.0f, 360.0f, "%.0f deg");
        ImGui::SliderFloat("Object Size", &env.objectSize, 0.2f, 3.0f, "%.2fx");

        ImGui::SeparatorText("Bebot");
        ImGui::SliderFloat("Bebot Size", &env.bebotSize, 1.0f, 10.0f, "%.1f");

        ImGui::EndTabItem();
    }

    if (ImGui::BeginTabItem("Docker")) {
        DrawDockerTab();
        ImGui::EndTabItem();

    }
    ImGui::EndTabBar();
}


