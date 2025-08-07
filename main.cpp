#include <iostream>
#include <string>

#include "raylib.h"

#include "Structs/WindowSettings.h"
#include "Classes/Item.h"
#include "Classes/Map.h"
#include "Classes/Characters/ChildCharacters/Enemy.h"
#include "Classes/Characters/ChildCharacters/Player.h"
#include "Classes/Components/HealthComponent.h"

int main()
{
    constexpr WindowSettings Window(800, 800, "Adar");
    InitWindow(Window.width, Window.height, Window.name);

    Map Map(LoadTexture("Resources/maps/Magenta.png"), 4);

    Player Adar(LoadTexture("Resources/characters/Adar.png"), 3);
    Adar.SetScreenPos(Window);
    Adar.SetWorldPos(Vector2(200, 2540));

    Enemy Enemy(LoadTexture("Resources/characters/Adar.png"), 2);
    Enemy.SetTarget(&Adar);
    Enemy.SetWorldPos(Vector2(300, 2500));

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);

        const float DeltaTime = GetFrameTime();
        const Vector2 WorldPos = Adar.GetWorldPos();

        // Draw map
        Map.Render(WorldPos);

        // Draw enemy
        Enemy.Render();
        Enemy.RenderHealth();
        Enemy.Tick(DeltaTime);

        // Adar
        Adar.Render(true);
        Adar.RenderHealth(Vector2(10, 10), 32);
        Adar.Tick(DeltaTime);
        if (Adar.GetWorldPos().x < 0 ||
            Adar.GetWorldPos().y < 0 ||
            Adar.GetWorldPos().x + Window.width > static_cast<float>(Map.GetTexture().width) * Map.GetScale() ||
            Adar.GetWorldPos().y + Window.height > static_cast<float>(Map.GetTexture().height) * Map.GetScale()) Adar.UndoMovement();

        if (const Item* collision = Map.CheckForCollision(Adar))
        {
            if (!collision->bTrigger) Adar.UndoMovement();
            std::cout << "Colliding " << collision->GetName() << std::endl;
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionRecs(Adar.GetPunchCollisionRec(), Enemy.GetCollisionRec())) Enemy.health_comp_->TakeDamage(60);

        EndDrawing();
    }

    CloseWindow();
}
