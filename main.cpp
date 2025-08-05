#include "raylib.h"

#include "WindowSettings.h"
#include "Classes/Character.h"
#include "Classes/Item.h"
#include "Classes/Map.h"

int main()
{
    constexpr WindowSettings Window(800, 800, "Adar");
    InitWindow(Window.width, Window.height, Window.name);

    Map Map(LoadTexture("Resources/maps/Magenta.png"), 4);

    Character Adar(LoadTexture("Resources/characters/Adar.png"), 3);
    Adar.SetScreenPos(Window);
    Adar.SetWorldPos(Vector2(200, 2540));

    const Item CoolTea(LoadTexture("Resources/items/Tea-cool.png"), Vector2(1200, 900), 0.3f);
    Map.AddItem(CoolTea);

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

        if (Map.CheckForCollision(Adar, Window)) Adar.UndoMovement();

        const Rectangle rec = CoolTea.GetCollisionRec(Adar.GetWorldPos());
        const Rectangle AdarRec = Adar.GetCollisionRec(Window);

        DrawRectangle(rec.x, rec.y, rec.width, rec.height, RED);
        DrawRectangle(AdarRec.x, AdarRec.y, AdarRec.width, AdarRec.height, GREEN);

        EndDrawing();
    }

    CloseWindow();
}
