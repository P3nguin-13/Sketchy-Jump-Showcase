# Sketchy Jump

**Dumitru G. · Gameplay programming and level design**  
Humber College team project · C++ · raylib · tmxlite · Tiled

Sketchy Jump is a five-level platformer where players can trade a safer landing for a faster route. My work focused on designing the levels, loading them into the game and giving players two ways to recover from a missed jump.

## Level 5 · Item Trials

Do you spend a cloud to reach a narrow shortcut, or keep it to recover from a missed jump? I designed Item Trials around that decision. The first shortcut starts with a 60-pixel-wide platform. The expert route later in the level narrows one landing to 44 pixels.

### Item Mechanics

**BottleCloud**
- Activation: Press Z
- Effect: Allows the player to perform an additional jump while airborne.
- Limitation: The player must land before using another cloud.

**CoolShoes**
- Activation: Hold X
- Effect: Doubles the player's horizontal movement speed.
- Duration: 3 seconds.
- Cooldown: 5 seconds.

The map contains 25 clouds, 18 pairs of shoes and six checkpoint markers. I placed the pickups as points in a separate `Items` layer in Tiled. The C++ loader uses each point’s name to create the right pickup. Collecting it adds one use to the inventory and removes the pickup from the course.

### What to try in the game

1. Select **5**. Move with the arrow keys and jump with **Space**. Collect the first cloud and shoes.
2. Jump toward the upper route and press **Z** in midair. Try **X** on the next approach and compare where you land.
3. After reaching a checkpoint, press **R**. Unused items stay in the inventory, but an active speed boost ends. Press **T** to reset the course, clear the inventory and restore the pickups.

The game plays distinct sounds for collecting an item, activating a boost, landing and setting a new record.

## One missed jump, two choices

Halfway through Level 4, the player can activate a checkpoint. If they miss the next jump, they can keep practising that section or start a fresh timed attempt.

|### Respawn and Restart Mechanics

**Respawn (R)**
- Activated when the player falls or presses R.
- Returns the player to the most recently activated checkpoint.
- Returns the player to the starting position if no checkpoint is active.
- Keeps the timer running and preserves checkpoint progress.

**Restart Level (T)**
- Activated by pressing T.
- Returns the player to the beginning of the level.
- Resets the timer to zero.
- Clears all checkpoint progress.

Both actions increment the restart counter. Keeping the clock running through a respawn means a player can finish the course without losing their progress, while the time spent on a missed jump still counts.

![Level 4 checkpoint showing the difference between the marker and the landing position](checkpoint.svg)

## How I connected Tiled to C++

I separated the geometry from the gameplay markers in Tiled object layers. The loader reads rectangles and polygons from `Platforms` and looks for `Spawn`, `Finish` and optional `Checkpoint` objects in `Markers`. This let me move a landing or change a route in Tiled without editing a list of coordinates in C++.

A checkpoint has two jobs. It needs an area the player can touch and a safe place to put them after a fall. In Level 4 the marker sits 20 pixels above a platform. The loader checks nearby platform tops, excludes positions too close to an edge and chooses the nearest valid surface. It keeps the marker’s horizontal position and uses the platform top for the player’s feet. If no surface qualifies, the loader logs a warning and skips that checkpoint.

## Comparing runs

The HUD shows elapsed time, the level record and the restart count. At the finish, the game saves a positive time if it is the first record or faster than the previous one. Each level has its own entry in `SketchyJump_best_times.txt`, so finishing the short opening level never overwrites a Level 4 record.

## Project scope

This is a portfolio case study of my contributions to the team project developed under the name Midstone. The team’s source code, original maps and game assets remain in the project repository.
Sketchy Jump was developed as a collaborative project at Humber College under the project name Midstone. This repository showcases the game and my individual contributions to level design, map integration, checkpoint systems, item placement and time tracking.

[More projects on my GitHub profile](https://github.com/P3nguin-13)
