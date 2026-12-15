#pragma once
#include "Scene.h"

// This is a class that you'll want to copy to create a new scene
// Don't use this file / class specifically please, just copy it

class SceneBase : public Scene
{
private:
	// SCENE UNIQUE VARIABLES HERE

public:
	explicit SceneBase();
	virtual ~SceneBase();
	virtual void HandleInput() override;
	virtual void Update(const float deltaTime) override;
	virtual void Draw() override;
};

