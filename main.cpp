#include <iostream>
#include <string>

#include "raylib.h"
#include "Classes/Config.h"

#include "Structs/WindowSettings.h"
#include "Classes/Map.h"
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
    adar.SetWorldPos(Vector2(200, 2540));

    Enemy bob(LoadTexture("Resources/characters/Adar.png"), 2);
    bob.SetTarget(&adar);
    bob.SetWorldPos(Vector2(800, 2500));

    Game game(window, *map, adar);
    //game.AddEnemy(&bob);

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        game.Render(true);
        game.Tick(GetFrameTime());

        EndDrawing();
    }

    CloseWindow();
}
