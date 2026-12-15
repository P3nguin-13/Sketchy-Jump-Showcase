#pragma once

class Scene;

class SceneManager
{
private:
    Scene* currentScene = nullptr;

    // keept existing scene numbers so menu still works
    enum class SCENES
    {
        SCENEBASE = 0,
        MAINMENU = 1,
        LEVELSELECT = 2,
        LEVEL = 3,
        LEVEL_TWO = 4,
        LEVEL_THREE = 5,
        LEVEL_FOUR = 6,
        LEVEL_FIVE = 7
    };

public:
    ~SceneManager();
    void Initialize();
    void ChangeScene(SCENES num);
    int RunScene();
};
