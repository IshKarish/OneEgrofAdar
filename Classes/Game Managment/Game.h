#pragma once
#include <vector>

struct WindowSettings;
class Enemy;
class Player;
class Map;

class Game
{
    WindowSettings window_;
    Map& map_;
    Player& player_;
    std::vector<Enemy> enemies_;

public:
    Game(const WindowSettings& window, Map& map, Player& player, const std::vector<Enemy> &enemies);

    void Tick(float DeltaTime);
    void Render();

    void AddEnemy(const Enemy& enemy) { enemies_.push_back(enemy); }
};
