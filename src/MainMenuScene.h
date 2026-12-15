#pragma once
#include "Scene.h"

class MainMenu : public Scene
{
private:
	bool startButton = false;
	bool closeButton = false;

public:
	explicit MainMenu();
	virtual ~MainMenu();
	virtual void HandleInput() override;
	virtual void Update(const float deltaTime) override;
	virtual void Draw() override;
};

