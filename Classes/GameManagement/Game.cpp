#include "Game.h"

#include <iostream>

#include "../Components/HealthComponent.h"

Game::Game(WindowSettings& window, Map& map, Player& player) :
    window_(&window), map_(&map), player_(&player)
{

}

void Game::Tick(const float DeltaTime)
{
    player_->Tick(DeltaTime);

    if (player_->GetWorldPos().x < 0 ||
        player_->GetWorldPos().y < 0 ||
        player_->GetWorldPos().x + window_->width > static_cast<float>(map_->GetTexture().width) * map_->GetScale() ||
        player_->GetWorldPos().y + window_->height > static_cast<float>(map_->GetTexture().height) * map_->GetScale()) player_->UndoMovement();

    if (const Object* collision = map_->CheckForCollision(*player_))
    {
        if (!collision->bTrigger) player_->UndoMovement();
        std::cout << "Colliding " << collision->GetName() << std::endl;
    }

    for (Enemy* enemy : enemies_)
    {
        enemy->Tick(DeltaTime);
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionRecs(player_->GetCollisionRec(), enemy->GetCollisionRec()))
            enemy->health_comp_->TakeDamage(30);
    }
}

void Game::Render(const bool renderDebugColliders)
{
    map_->Render(player_->GetWorldPos(), renderDebugColliders);

    player_->Render(renderDebugColliders);
    player_->RenderHealth(Vector2(10, 10), 32);

    for (Enemy* enemy: enemies_)
    {
        enemy->Render();
        enemy->RenderHealth();
    }
}
