
cmake_minimum_required(VERSION 3.20)

project(Bebot_Testing_Platform LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/imgui)

add_library(imgui STATIC
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
)

target_include_directories(imgui PUBLIC
        ${IMGUI_DIR}
)

set(RLIMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/rlImGui)

add_library(rlimgui STATIC
        ${RLIMGUI_DIR}/rlImGui.cpp
)

target_include_directories(rlimgui PUBLIC
        ${RLIMGUI_DIR}
)

target_link_libraries(rlimgui PUBLIC
        imgui
        raylib
)



add_executable(Bebot_Testing_Platform
        Src/main.cpp
        Src/GUI/LoadEnvirnoment.cpp
        Src/GUI/LoadEnvirnoment.h
        Src/GUI/GuiWindow.cpp
        Src/GUI/GuiWindow.h
        Src/Docker/DockerManager.cpp
        Src/Docker/DockerManager.h
        Src/GUI/EnvSettings.h
)

target_link_libraries(Bebot_Testing_Platform PRIVATE
        raylib
        imgui
        rlimgui
        CURL::libcurl
        nlohmann_json::nlohmann_json
)
