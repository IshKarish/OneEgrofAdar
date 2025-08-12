#pragma once

#include "../Utilities/FileUploader.h"
#include "../../Enums/EGameState.h"
#include "../../Structs/WindowSettings.h"
#include "../LevelStuff/Map.h"
#include "../Characters/ChildCharacters/Enemy.h"
#include "../Characters/ChildCharacters/Player.h"

class Game
{
    WindowSettings* window_;
    Map* map_;
    Player* player_;
    std::vector<Enemy*> enemies_;

    int enemy_counter;

public:
    Game(WindowSettings& window, Map& map, Player& player);

    void HandleMenu();
    void Tick(float deltaTime);
    void Render(bool renderDebugColliders = false);

    void AddEnemy(Enemy* enemy) { enemies_.push_back(enemy); }

    void Clean();

    FileUploader uploader_;

    // Actual gaming
    void HandleGame(float deltaTime, bool renderDebugColliders = false);
    void HandleFileUpload();

    bool enable_enemy_tick;
    EGameState game_state;

    std::string hit_sound_path;
};
