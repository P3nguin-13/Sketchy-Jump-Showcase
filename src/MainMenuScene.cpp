#include "GameAudio.h"
#include "MainMenuScene.h"
#include "raylib.h"
#include "raygui.h"

MainMenu::MainMenu() 
{ 
	// CREATION FUNCTIONALITY HERE
}

MainMenu::~MainMenu()
{
	// DESTRUCTION FUNCTIONALITY HERE
}

void MainMenu::HandleInput()
{
	// When you want to change the scene, set this variable to the number correlating to the scene you wanna change to (every scene has it)
	// Check SceneManager.h to see the enum / order
	if (startButton) {
		changeScene = 2; // To level select
	}
	else if (closeButton) {
		changeScene = -2; // Quit out
	}
}

void MainMenu::Update(const float deltaTime) {}

void MainMenu::Draw()
{
	ClearBackground(WHITE);
	DrawText("Sketchy Jump!", (GetScreenWidth() / 2) - 110, 160, 32, BLACK);

	// Buttons
	startButton = GuiButton(Rectangle{ float((GetScreenWidth() / 2) - (150 / 2)), 225, 150, 50 }, "Play");
	closeButton = GuiButton(Rectangle{ float((GetScreenWidth() / 2) - (150 / 2)), 300, 150, 50 }, "Quit");
    if (startButton || closeButton) GameAudio::Get().Play(GameAudio::Click);
}
