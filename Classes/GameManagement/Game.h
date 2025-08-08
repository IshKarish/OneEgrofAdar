#pragma once

#include "../FileUploader.h"
#include "../../Structs/WindowSettings.h"
#include "../Levels/Map.h"
#include "../Characters/ChildCharacters/Enemy.h"
#include "../Characters/ChildCharacters/Player.h"

class Game
{
    WindowSettings* window_;
    Map* map_;
    Player* player_;
    std::vector<Enemy*> enemies_;

    bool enable_enemy_tick;

    FileUploader uploader_;

public:
    Game(WindowSettings& window, Map& map, Player& player);

    void Tick(float deltaTime);
    void Render(bool renderDebugColliders = false);

    void SetEnemyTick(const bool allowTick = true) { enable_enemy_tick = allowTick; }
    void AddEnemy(Enemy* enemy) { enemies_.push_back(enemy); }

    // Actual gaming
    void HandleGame(float deltaTime, bool renderDebugColliders = false);
    void HandleFileUpload();
};
