#pragma once

#include "../../Structs/WindowSettings.h"
#include "../Map.h"
#include "../Characters/ChildCharacters/Enemy.h"
#include "../Characters/ChildCharacters/Player.h"

class Game
{
    WindowSettings* window_;
    Map* map_;
    Player* player_;
    std::vector<Enemy*> enemies_;

public:
    Game(WindowSettings& window, Map& map, Player& player);

    void Tick(float DeltaTime);
    void Render(bool renderDebugColliders = false);

    void AddEnemy(Enemy* enemy) { enemies_.push_back(enemy); }
};
