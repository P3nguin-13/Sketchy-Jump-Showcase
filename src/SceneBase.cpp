#include "SceneBase.h"
#include "raylib.h"

SceneBase::SceneBase() 
{ 
	// CREATION FUNCTIONALITY HERE
}

SceneBase::~SceneBase()
{
	// DESTRUCTION FUNCTIONALITY HERE
}

void SceneBase::HandleInput()
{
	// INPUT FUNCTIONALITY HERE
}

void SceneBase::Update(const float deltaTime)
{
	// OPERATIONS HERE
}

void SceneBase::Draw()
{
	// DRAW CALLS HERE
	ClearBackground(WHITE);
	DrawText("Hey all, Scott here!", 190, 200, 20, RED);
}
