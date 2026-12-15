#include "GameAudio.h"
#include "LevelSelect.h"
#include "raylib.h"
#include "raygui.h"

LevelSelect::LevelSelect() 
{ 
	// creation functionality here
}

LevelSelect::~LevelSelect()
{
	// destruction functionality here
}

void LevelSelect::HandleInput()
{
	// open one of the five levels based on button click
	if (levelOneButton) { changeScene = 3; }
	else if (levelTwoButton) { changeScene = 4; }
	else if (levelThreeButton) { changeScene = 5; }
	else if (levelFourButton) { changeScene = 6; }
    else if (levelFiveButton) { changeScene = 7; }
}

void LevelSelect::Update(const float deltaTime) {}

void LevelSelect::Draw()
{
	ClearBackground(WHITE);
	DrawText("Pick a Level!", (GetScreenWidth() / 2) - 100, 125, 32, BLACK);

    const float left = GetScreenWidth() * 0.5f - 172.0f;
    const float y = GetScreenHeight() * 0.5f - 25.0f;
    levelOneButton = GuiButton({ left, y, 56, 50 }, "1");
    levelTwoButton = GuiButton({ left + 72, y, 56, 50 }, "2");
    levelThreeButton = GuiButton({ left + 144, y, 56, 50 }, "3");
    levelFourButton = GuiButton({ left + 216, y, 56, 50 }, "4");
    levelFiveButton = GuiButton({ left + 288, y, 56, 50 }, "5");
    if (levelOneButton || levelTwoButton || levelThreeButton || levelFourButton || levelFiveButton)
        GameAudio::Get().Play(GameAudio::Click);
}
