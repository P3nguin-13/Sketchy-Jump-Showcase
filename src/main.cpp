#include "GameAudio.h"
#include <raylib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include <iostream>
#include "SceneManager.h"
int main(void)
{
    
    SceneManager* sm = new SceneManager();

    bool gameShouldClose = false;

    // Set screen parameters
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Sketchy Jump");

    SetTargetFPS(60);
    GameAudio::Get().Initialize();

    sm->Initialize();

    // Main game loop
    while (!WindowShouldClose() && !gameShouldClose)    // Detect window close button or ESC key
    {
        if (sm->RunScene() == -1) { gameShouldClose = true; }
        GameAudio::Get().Update();
    }

    // De-initialization stuff
    delete sm;
    sm = nullptr;
    GameAudio::Get().Shutdown();
    CloseWindow();

    return 0;
}