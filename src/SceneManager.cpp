#include "GameAudio.h"
#include "SceneManager.h"
#include "Scene.h"
#include "SceneBase.h"
#include "LevelScene.h"
#include "MainMenuScene.h"
#include "LevelSelect.h"
#include "raylib.h"

#include <iostream>

SceneManager::~SceneManager()
{
    if (currentScene != nullptr)
    {
        currentScene->OnDestroy();
        delete currentScene;
        currentScene = nullptr;
    }
}

void SceneManager::Initialize()
{
    ChangeScene(SCENES::MAINMENU);
}

void SceneManager::ChangeScene(SCENES num)
{
    Scene* nextScene = nullptr;
    switch (num)
    {
    case SCENES::SCENEBASE:
        nextScene = new SceneBase();
        break;
    case SCENES::MAINMENU:
        nextScene = new MainMenu();
        break;
    case SCENES::LEVELSELECT:
        nextScene = new LevelSelect();
        break;
    case SCENES::LEVEL:
        nextScene = new LevelScene(1);
        break;
    case SCENES::LEVEL_TWO:
        nextScene = new LevelScene(2);
        break;
    case SCENES::LEVEL_THREE:
        nextScene = new LevelScene(3);
        break;
    case SCENES::LEVEL_FOUR:
        nextScene = new LevelScene(4);
        break;
    case SCENES::LEVEL_FIVE:
        nextScene = new LevelScene(5);
        break;
    default:
        // stay on current scene if the requested scene doesnt work
        if (currentScene != nullptr) currentScene->changeScene = -1;
        return;
    }

    if (!nextScene->OnCreate())
    {
        nextScene->OnDestroy();
        delete nextScene;
        if (currentScene != nullptr) currentScene->changeScene = -1;
        return;
    }

    if (currentScene != nullptr)
    {
        currentScene->OnDestroy();
        delete currentScene;
    }
    currentScene = nextScene;
    GameAudio::Get().SetWalking(false);
    GameAudio::Get().MenuMusic(num == SCENES::MAINMENU || num == SCENES::LEVELSELECT);
}

int SceneManager::RunScene()
{
    if (currentScene == nullptr) return -1;

    // read button clicks saved during the previous frame
    currentScene->HandleInput();
    const int request = currentScene->changeScene;
    if (request == -2) return -1;
    if (request != -1) ChangeScene(static_cast<SCENES>(request));

    if (currentScene == nullptr) return -1;
    currentScene->Update(GetFrameTime());

    BeginDrawing();
    currentScene->Draw();
    EndDrawing();
    return 0;
}
