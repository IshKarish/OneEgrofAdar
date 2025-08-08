#include <iostream>
#include <string>

#include "raylib.h"
#include "Classes/GameManagement/Config.h"

#include "Structs/WindowSettings.h"
#include "Classes/Levels/Map.h"
#include "Classes/Characters/ChildCharacters/Enemy.h"
#include "Classes/Characters/ChildCharacters/Player.h"
#include "Classes/GameManagement/Game.h"

int main()
{
    WindowSettings window(800, 800, "Adar");
    InitWindow(window.width, window.height, window.name);

    Map* map = Config::Magenta();

    Player adar(LoadTexture("Resources/characters/Adar.png"), 3, 16);
    adar.SetScreenPos(window);
    adar.SetWorldPos(Vector2(1200, 800)); // Vector2(200, 2540)

    Enemy bob(LoadTexture("Resources/characters/Adar.png"), 3);
    bob.SetTarget(&adar);
    bob.SetWorldPos(Vector2(200, 5000));

    Game game(window, *map, adar);
    game.AddEnemy(&bob);

    std::string text;

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        //game.HandleGame(GetFrameTime());
        game.HandleFileUpload();

        EndDrawing();
    }

    CloseWindow();
}
