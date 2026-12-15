#pragma once

#include "raylib.h"
#include "raymath.h"
#include "Obstacle.h"
#include "Timer.h"

class Item;

class Player {
public:
	Player();
	~Player();
	Vector2 pos;
	float spd;
	bool canJump;
	bool canDash;
	char facing;
	int g;
	float jumpSpeed;
	float moveSpeed;
	float speedMult;

	int clouds;
	int shoes;

	Timer shoeTimer;
	Timer shoeCooldown;

	bool canCloud;

	bool cooldownOn;
	bool shoesInUse;

	void UseCloud();
	void UseShoes();

public:
	void AddItem(Item newItem);

	void UpdatePlayer(Obstacle* envItems, int envItemsLength, float deltaTime); // will be messed with later
	void UpdatePlayer(Obstacle* envItems, float deltaTime); 

	void Move(float deltaTime); 
	
};
