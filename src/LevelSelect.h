#pragma once
#include "Scene.h"

class LevelSelect : public Scene
{
private:
	bool levelOneButton = false;
	bool levelTwoButton = false;
	bool levelThreeButton = false;
	bool levelFourButton = false;
    bool levelFiveButton = false;

public:
	explicit LevelSelect();
	virtual ~LevelSelect();
	virtual void HandleInput() override;
	virtual void Update(const float deltaTime) override;
	virtual void Draw() override;
};

