#pragma once
#include "raylib.h"

enum class ItemTypes {
	BOTTLECLOUD = 0,
	COOLSHOES
};

class Item
{
private:
	Color color;
public:
	Item(Vector2 p, float r, ItemTypes t);
	ItemTypes type;

	Vector2 pos;
	float radius;

	void Draw();
};

