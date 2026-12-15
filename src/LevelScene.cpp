#include "GameAudio.h"
#include "LevelScene.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>
#include <tmxlite/Map.hpp>
#include <tmxlite/ObjectGroup.hpp>

namespace
{
    std::string BestTimesPath()
    {
        // Store local records outside the repository and build folders.
#ifdef _WIN32
        const char* folder = std::getenv("LOCALAPPDATA");
#else
        const char* folder = std::getenv("HOME");
#endif
        if (folder && folder[0])
            return std::string(folder) + "/SketchyJump_best_times.txt";
        return std::string(GetApplicationDirectory()) + "SketchyJump_best_times.txt";
    }

    std::array<double, 5> ReadBestTimes()
    {
        std::array<double, 5> times = {{ -1, -1, -1, -1, -1 }};
        std::ifstream input(BestTimesPath());
        int level;
        double seconds;
        while (input >> level >> seconds)
            if (level >= 1 && level <= 5 && std::isfinite(seconds) && seconds > 0)
                times[level - 1] = seconds;
        return times;
    }

    bool WriteBestTime(int level, double seconds)
    {
        auto times = ReadBestTimes();
        double& record = times[level - 1];
        if (record < 0 || seconds < record) record = seconds;
        std::ofstream output(BestTimesPath(), std::ios::trunc);
        if (!output) return false;
        output << std::setprecision(12);
        for (int i = 0; i < 5; ++i)
            if (times[i] > 0) output << i + 1 << ' ' << times[i] << '\n';
        output.close();
        return !output.fail();
    }
}

LevelScene::LevelScene(int number) : levelNumber(number) {}
LevelScene::~LevelScene() { OnDestroy(); }

bool LevelScene::OnCreate()
{
    OnDestroy();
    const char* names[] = { "Tiled Course", "Split Decision", "Final Ascent", "Long Run", "Item Trials" };
    if (levelNumber < 1 || levelNumber > 5) return false;
    levelName = names[levelNumber - 1];
    envItems = new Obstacle();
    player = new Player();
    if (!LoadTiledMap()) return false;
    envItems->rect = platforms;
    for (const auto& shape : platformShapes) envItems->shapes.push_back(shape.get());
    camera.rotation = 0;
    camera.zoom = 1;
    camera.offset = { GetScreenWidth() * 0.40f, GetScreenHeight() * 0.60f };
    fastestTime = ReadBestTimes()[levelNumber - 1];
    elapsedTime = 0;
    restartCount = 0;
    activeCheckpoint = -1;
    bestSaveFailed = false;
    completed = false;
    respawnPosition = spawn;
    ResetPlayer();
    return true;
}

bool LevelScene::LoadTiledMap()
{
    const std::string relativePath = "Production/level" + std::to_string(levelNumber) + ".tmx";
    std::string path = relativePath;
    if (!FileExists(path.c_str())) path = std::string(GetApplicationDirectory()) + relativePath;
    tmx::Map map;
    if (!map.load(path))
    {
        TraceLog(LOG_ERROR, "Could not load Tiled map: %s", path.c_str());
        return false;
    }

    struct Marker { Rectangle area; bool point; };
    std::vector<Marker> checkpointMarkers;
    bool foundSpawn = false;
    bool foundFinish = false;
    platforms.clear();
    platformShapes.clear();
    checkpoints.clear();
    items.clear();
    for (const auto& layer : map.getLayers())
    {
        if (layer->getType() != tmx::Layer::Type::Object) continue;
        const auto offset = layer->getOffset();
        for (const auto& object : layer->getLayerAs<tmx::ObjectGroup>().getObjects())
        {
            const auto position = object.getPosition();
            const auto bounds = object.getAABB();
            Rectangle rect = { position.x + offset.x, position.y + offset.y,
                               bounds.width, bounds.height };
            const bool point = object.getShape() == tmx::Object::Shape::Point;
            const bool rectangle = object.getShape() == tmx::Object::Shape::Rectangle
                && object.getRotation() == 0 && object.getTileID() == 0
                && rect.width > 0 && rect.height > 0;
            if (layer->getName() == "Platforms")
            {
                std::vector<Vector2> vertices;
                const bool polygon = object.getShape() == tmx::Object::Shape::Polygon;
                if (polygon) {
                    for (const auto& vertex : object.getPoints()) vertices.push_back({vertex.x, vertex.y});
                }
                else if (object.getShape() == tmx::Object::Shape::Rectangle && object.getTileID() == 0 && rect.width > 0 && rect.height > 0)
                    vertices = {{0,0},{rect.width,0},{rect.width,rect.height},{0,rect.height}};
                if (vertices.size() < 3) {
                    TraceLog(LOG_WARNING, "Ignoring platform %u: use a rectangle or a simple polygon", object.getUID());
                    continue;
                }
                const float angle = object.getRotation() * DEG2RAD;
                for (Vector2& vertex : vertices) {
                    const float x = vertex.x, y = vertex.y;
                    vertex = { rect.x + x*std::cos(angle)-y*std::sin(angle),
                               rect.y + x*std::sin(angle)+y*std::cos(angle) };
                }
                float twiceArea = 0;
                for (size_t i=0; i<vertices.size(); ++i) {
                    const auto a=vertices[i], b=vertices[(i+1)%vertices.size()];
                    twiceArea += a.x*b.y-b.x*a.y;
                }
                if (!std::isfinite(twiceArea) || std::fabs(twiceArea)<0.01f) {
                    TraceLog(LOG_WARNING, "Ignoring degenerate platform %u", object.getUID());
                    continue;
                }
                if (rectangle) platformShapes.push_back(std::make_unique<RectanglePlatform>(rect));
                else platformShapes.push_back(std::make_unique<PolygonPlatform>(std::move(vertices)));
                platforms.push_back(platformShapes.back()->Bounds());
            }
            else if (layer->getName() == "Items" && levelNumber == 5 && point)
            {
                if (object.getName() == "BottleCloud")
                    items.emplace_back(Vector2{ rect.x, rect.y }, 12.0f, ItemTypes::BOTTLECLOUD);
                else if (object.getName() == "CoolShoes")
                    items.emplace_back(Vector2{ rect.x, rect.y }, 12.0f, ItemTypes::COOLSHOES);
                else TraceLog(LOG_WARNING, "Unknown item marker: %s", object.getName().c_str());
            }
            else if (layer->getName() == "Markers")
            {
                if (object.getName() == "Spawn" && point)
                {
                    spawn = { rect.x, rect.y };
                    foundSpawn = true;
                }
                else if (object.getName() == "Finish" && rectangle)
                {
                    finish = rect;
                    foundFinish = true;
                }
                else if (object.getName() == "Checkpoint" && (point || rectangle))
                    checkpointMarkers.push_back({ rect, point });
            }
        }
    }
    if (platforms.empty() || !foundSpawn || !foundFinish)
    {
        TraceLog(LOG_ERROR, "Map needs Platforms rectangles and Markers named Spawn and Finish");
        return false;
    }

    // Preserve the existing maps' position relative to the camera.
    const float shiftY = 380 - spawn.y;
    spawn.y += shiftY;
    finish.y += shiftY;
    for (Item& item : items) item.pos.y += shiftY;
    initialItems = items;
    fallLimit = -std::numeric_limits<float>::max();
    for (Rectangle& platform : platforms)
    {
        platform.y += shiftY;
        fallLimit = std::max(fallLimit, platform.y + platform.height);
    }
    for (auto& shape : platformShapes) shape->TranslateY(shiftY);
    fallLimit += 250;

    for (Marker marker : checkpointMarkers)
    {
        marker.area.y += shiftY;
        const float x = marker.area.x + (marker.point ? 0 : marker.area.width * 0.5f);
        const float bottom = marker.area.y + (marker.point ? 0 : marker.area.height);
        const Platform* landing = nullptr;
        float landingY = 0;
        float nearest = 161;
        for (const auto& shape : platformShapes)
        {
            const Rectangle platform = shape->Bounds();
            float surfaceY;
            if (!shape->SurfaceAt(x, surfaceY)) continue;
            const float distance = surfaceY - bottom;
            if (x >= platform.x + 6 && x <= platform.x + platform.width - 6
                && distance >= -8 && distance <= 160 && std::fabs(distance) < nearest)
            {
                landing = shape.get();
                landingY = surfaceY;
                nearest = std::fabs(distance);
            }
        }
        if (!landing)
        {
            TraceLog(LOG_WARNING, "Checkpoint ignored: put it above a platform with at least 12 pixels of width");
            continue;
        }
        Rectangle trigger = marker.area;
        if (marker.point)
            trigger = { x - 24, marker.area.y - 24, 48,
                        std::max(48.0f, landingY - marker.area.y + 32) };
        // The movement code treats player.pos as the landing point at platform top.
        Checkpoint checkpoint;
        checkpoint.trigger = trigger;
        checkpoint.respawn = { x, landingY };
        checkpoints.push_back(checkpoint);
    }
    return true;
}

void LevelScene::OnDestroy()
{
    GameAudio::Get().SetWalking(false);
    delete player;
    player = nullptr;
    delete envItems;
    envItems = nullptr;
    platforms.clear();
    platformShapes.clear();
    checkpoints.clear();
    items.clear();
    initialItems.clear();
}

void LevelScene::ResetPlayer()
{
    GameAudio::Get().SetWalking(false);
    if (!player) return;
    player->pos = respawnPosition;
    player->spd = 0;
    player->moveSpeed = 200.0f; // Clear the current dash boost on respawn.
    player->canJump = true;
    player->canDash = true;
    player->canCloud = true;
    player->speedMult = 1.0f;
    player->shoesInUse = false;
    player->cooldownOn = false;
    player->shoeTimer = Timer(3.0f);
    player->shoeCooldown = Timer(5.0f);
    player->facing = 'r';
    camera.target = player->pos;
}

void LevelScene::Respawn()
{
    ++restartCount;
    ResetPlayer();
    // Keep the timer running through deaths and checkpoint respawns.
}

void LevelScene::RestartLevel()
{
    ++restartCount;
    elapsedTime = 0;
    items = initialItems;
    player->clouds = 0;
    player->shoes = 0;
    completed = false;
    bestSaveFailed = false;
    activeCheckpoint = -1;
    for (Checkpoint& checkpoint : checkpoints) checkpoint.activated = false;
    respawnPosition = spawn;
    ResetPlayer();
}

void LevelScene::HandleInput()
{
    if (IsKeyPressed(KEY_BACKSPACE) || (completed && IsKeyPressed(KEY_ENTER)))
    {
        changeScene = 2;
        return;
    }
    if (IsKeyPressed(KEY_T)) RestartLevel();
    else if (IsKeyPressed(KEY_R))
    {
        if (completed) RestartLevel();
        else Respawn();
    }
}

void LevelScene::CompleteLevel()
{
    completed = true;
    GameAudio::Get().SetWalking(false);
    if (elapsedTime > 0 && (fastestTime < 0 || elapsedTime < fastestTime))
    {
        fastestTime = elapsedTime;
        GameAudio::Get().Play(GameAudio::HighScore);
        bestSaveFailed = !WriteBestTime(levelNumber, fastestTime);
        if (bestSaveFailed) TraceLog(LOG_WARNING, "Could not save best times to %s", BestTimesPath().c_str());
    }
}

void LevelScene::Update(const float deltaTime)
{
    if (!player || !envItems || changeScene != -1) return;
    if (!completed)
    {
        elapsedTime += std::max(0.0f, deltaTime);
        player->UpdatePlayer(envItems, deltaTime);
        if (player->pos.y > fallLimit)
            Respawn();
        else
        {
            for (int i = 0; i < static_cast<int>(checkpoints.size()); ++i)
            {
                Checkpoint& checkpoint = checkpoints[i];
                if (!checkpoint.activated && CheckCollisionCircleRec(player->pos, 5, checkpoint.trigger))
                {
                    checkpoint.activated = true;
                    GameAudio::Get().Play(GameAudio::PowerUp);
                    activeCheckpoint = i;
                    respawnPosition = checkpoint.respawn;
                }
            }
            // Erase returns the next pickup, including overlapping pickups.
            for (auto item = items.begin(); item != items.end();)
            {
                if (CheckCollisionCircles(player->pos, 5, item->pos, item->radius))
                {
                    player->AddItem(*item);
                    GameAudio::Get().Play(GameAudio::Pickup);
                    item = items.erase(item);
                }
                else ++item;
            }
            if (CheckCollisionCircleRec(player->pos, 5, finish)) CompleteLevel();
        }
    }
    camera.offset = { GetScreenWidth() * 0.40f, GetScreenHeight() * 0.60f };
    camera.target = player->pos;
}

void LevelScene::Draw()
{
    if (!player) return;
    const Color paper = { 250, 248, 237, 255 };
    const Color ruling = { 205, 220, 235, 255 };
    ClearBackground(paper);
    BeginMode2D(camera);
    const float left = camera.target.x - camera.offset.x;
    const float top = camera.target.y - camera.offset.y;
    const int firstLine = static_cast<int>(top / 30) * 30 - 30;
    for (int y = firstLine; y < top + GetScreenHeight() + 30; y += 30)
        DrawLineV({ left, static_cast<float>(y) }, { left + GetScreenWidth(), static_cast<float>(y) }, ruling);
    DrawLine(20, static_cast<int>(top), 20, static_cast<int>(top + GetScreenHeight()), Color{220, 135, 135, 255});
    for (const auto& platform : platformShapes) platform->Draw();
    DrawText("START", static_cast<int>(spawn.x - 15), static_cast<int>(spawn.y + 35), 16, GRAY);
    for (int i = 0; i < static_cast<int>(checkpoints.size()); ++i)
    {
        const Checkpoint& checkpoint = checkpoints[i];
        const Color color = i == activeCheckpoint ? DARKGREEN : checkpoint.activated ? GRAY : ORANGE;
        const Vector2 foot = checkpoint.respawn;
        DrawLineV(foot, { foot.x, foot.y - 40 }, color);
        DrawTriangle({ foot.x, foot.y - 40 }, { foot.x, foot.y - 20 }, { foot.x + 22, foot.y - 30 }, color);
        DrawText("CP", static_cast<int>(foot.x - 9), static_cast<int>(foot.y + 8), 12, color);
    }
    for (Item& item : items)
    {
        item.Draw();
        DrawText(item.type == ItemTypes::BOTTLECLOUD ? "Z" : "X",
                 static_cast<int>(item.pos.x - 4), static_cast<int>(item.pos.y - 7), 14, WHITE);
    }

    DrawLine(static_cast<int>(finish.x), static_cast<int>(finish.y), static_cast<int>(finish.x),
             static_cast<int>(finish.y + finish.height), DARKGREEN);
    DrawTriangle({finish.x, finish.y}, {finish.x, finish.y + 20}, {finish.x + 28, finish.y + 10}, GREEN);
    DrawCircleV(player->pos, 5, GOLD);
    EndMode2D();

    DrawRectangle(0, 0, GetScreenWidth(), 130, paper);
    DrawText(TextFormat("Time: %.2f s", elapsedTime), 15, 8, 22, DARKGRAY);
    if (fastestTime < 0) DrawText("Fastest: --", 15, 35, 19, DARKGRAY);
    else DrawText(TextFormat("Fastest: %.2f s", fastestTime), 15, 35, 19, DARKGREEN);
    DrawText(TextFormat("Restarts: %d", restartCount), 15, 60, 18, DARKGRAY);
    DrawText(TextFormat("Level %d - %s", levelNumber, levelName), 260, 10, 21, DARKGRAY);
    DrawText(activeCheckpoint < 0 ? "Checkpoint: start" : "Checkpoint saved", 260, 40, 18, DARKGRAY);
    DrawText("Arrows: move | Space: jump | Shift: boost", 15, 87, 14, DARKGRAY);
    if (levelNumber == 5)
    {
        DrawText(TextFormat("Z Cloud: %d | X Shoes: %d", player->clouds, player->shoes), 260, 62, 16, DARKGRAY);
        DrawText(player->shoesInUse ? "Shoes active" : player->cooldownOn ? "Shoes cooling down" : "Red: extra jump | Blue: speed", 260, 107, 14, DARKGRAY);
    }
    DrawText("R: respawn | T: restart | Backspace: levels", 15, GetScreenHeight() - 24, 14, DARKGRAY);
    if (completed)
    {
        const int width = std::min(GetScreenWidth() - 30, 540);
        const int x = (GetScreenWidth() - width) / 2;
        const int y = GetScreenHeight() / 2 - 80;
        DrawRectangle(x, y, width, 165, paper);
        DrawRectangleLines(x, y, width, 165, DARKGRAY);
        DrawText("COURSE COMPLETE!", x + 18, y + 15, 26, DARKGREEN);
        DrawText(TextFormat("Time: %.2f s   Restarts: %d", elapsedTime, restartCount), x + 18, y + 55, 18, DARKGRAY);
        DrawText("Enter: level selection   R: replay", x + 18, y + 90, 18, DARKGRAY);
        if (bestSaveFailed) DrawText("Best time could not be saved to disk", x + 18, y + 125, 16, MAROON);
    }
}

const Rectangle* LevelScene::GetPlatforms() const { return platforms.data(); }
int LevelScene::GetPlatformCount() const { return static_cast<int>(platforms.size()); }
