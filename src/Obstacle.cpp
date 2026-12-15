#include "Obstacle.h"


Obstacle::Obstacle() :
    rect{ { 0, 390, 240, 60 }, // Starting ground
        { 280, 390, 160, 60 }, // Small gap
        { 480, 340, 120, 24 }, // Raised platform
        { 640, 280, 140, 24 }, // Higher platform
        { 450, 220, 120, 24 }, // Return toward the left
        { 240, 160, 160, 24 } }  // Upper landing }
    , blocking{ 1 }
    

{}
Obstacle::~Obstacle() = default;
