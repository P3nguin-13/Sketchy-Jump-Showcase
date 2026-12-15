#pragma once
#include "Scene.h"
#include "Player.h"
#include "raylib.h"
#include "Item.h"
#include <vector>
#include <memory>
#include "Platform.h"

class LevelScene : public Scene
{
private:
    struct Checkpoint
    {
        Rectangle trigger;
        Vector2 respawn;
        bool activated = false;
    };

    int levelNumber;
    const char* levelName = "";
    std::vector<Rectangle> platforms; // Bounding rectangles for the existing accessor.
    std::vector<std::unique_ptr<Platform>> platformShapes;
    std::vector<Checkpoint> checkpoints;
    std::vector<Item> items;
    std::vector<Item> initialItems;
    Player* player = nullptr;
    Obstacle* envItems = nullptr;
    Camera2D camera = {};
    Vector2 spawn = {};
    Vector2 respawnPosition = {};
    Rectangle finish = {};
    float fallLimit = 0.0f;
    bool completed = false;
    double elapsedTime = 0.0;
    double fastestTime = -1.0;
    int restartCount = 0;
    int activeCheckpoint = -1;
    bool bestSaveFailed = false;

    bool LoadTiledMap();
    void ResetPlayer();
    void Respawn();
    void RestartLevel();
    void CompleteLevel();

public:
    explicit LevelScene(int number = 1);
    ~LevelScene() override;
    LevelScene(const LevelScene&) = delete;
    LevelScene& operator=(const LevelScene&) = delete;
    bool OnCreate() override;
    void OnDestroy() override;
    void HandleInput() override;
    void Update(const float deltaTime) override;
    void Draw() override;
    const Rectangle* GetPlatforms() const;
    int GetPlatformCount() const;
};
