#include <iostream>

#include "raylib.h"

#include "WindowSettings.h"
#include "Classes/Item.h"
#include "Classes/Map.h"
#include "Classes/Characters/Player.h"

int main()
{
    constexpr WindowSettings Window(800, 800, "Adar");
    InitWindow(Window.width, Window.height, Window.name);

    Map Map(LoadTexture("Resources/maps/Magenta.png"), 4);

    Player Adar(LoadTexture("Resources/characters/Adar.png"), 3);
    Adar.SetScreenPos(Window);
    Adar.SetWorldPos(Vector2(200, 2540));

    Item CoolTea("Cool tea", LoadTexture("Resources/items/Tea-cool.png"), Vector2(1200, 900), 0.3f);
    CoolTea.bTrigger = true;
    //Map.AddItem(CoolTea);

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        const Vector2 WorldPos = Adar.GetWorldPos();

        // Draw map
        Map.Render(WorldPos);

        // Adar
        Adar.Render();
        Adar.Tick(GetFrameTime());
        if (Adar.GetWorldPos().x < 0 ||
            Adar.GetWorldPos().y < 0 ||
            Adar.GetWorldPos().x + Window.width > static_cast<float>(Map.GetTexture().width) * Map.GetScale() ||
            Adar.GetWorldPos().y + Window.height > static_cast<float>(Map.GetTexture().height) * Map.GetScale()) Adar.UndoMovement();

        if (const Item* collision = Map.CheckForCollision(Adar))
        {
            if (!collision->bTrigger) Adar.UndoMovement();
            std::cout << "Colliding " << collision->GetName() << std::endl;
        }

        EndDrawing();
    }

    CloseWindow();
}
