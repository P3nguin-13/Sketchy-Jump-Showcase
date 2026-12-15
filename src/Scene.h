#pragma once

class Scene
{
public:
    virtual ~Scene() = default;

    // -1: stay in this scene; -2: request game exit.
    int changeScene = -1;

    // Menu scenes need no special resource setup or cleanup.
    virtual bool OnCreate() { return true; }
    virtual void OnDestroy() {}
    virtual void HandleInput() = 0;
    virtual void Update(const float deltaTime) = 0;
    virtual void Draw() = 0;
};
