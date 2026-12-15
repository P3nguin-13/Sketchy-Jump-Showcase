#pragma once

#include "raylib.h"
#include "raymath.h"
#include <vector>
#include "Platform.h"


class Obstacle {

public:
    Obstacle();
    ~Obstacle();
    std::vector<Rectangle> rect;
    std::vector<Platform*> shapes; // LevelScene owns these; Obstacle only borrows them.
    Rectangle platforms[6] = {
        { 0, 390, 240, 60 }, // Starting ground
        { 280, 390, 160, 60 }, // Small gap
        { 480, 340, 120, 24 }, // Raised platform
        { 640, 280, 140, 24 }, // Higher platform
        { 450, 120, 120, 24 }, // Return toward the left
        { 240, 160, 160, 24 }  // Upper landing
    };
    int blocking;


public:




};