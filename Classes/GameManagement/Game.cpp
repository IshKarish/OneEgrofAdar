#include "Game.h"

#include "../Components/HealthComponent.h"

Game::Game(WindowSettings& window, Map& map, Player& player) :
    window_(&window), map_(&map), player_(&player), enable_enemy_tick(false)
{

}

void Game::Tick(const float DeltaTime)
{
    player_->Tick(DeltaTime);

    if (player_->GetWorldPos().x < 0 ||
        player_->GetWorldPos().y < 0 ||
        player_->GetWorldPos().x + window_->width > static_cast<float>(map_->GetTexture().width) * map_->GetScale() ||
        player_->GetWorldPos().y + window_->height > static_cast<float>(map_->GetTexture().height) * map_->GetScale()) player_->UndoMovement();

    if (Object* collision = map_->CheckForCollision(*player_))
    {
        if (!collision->bTrigger) player_->UndoMovement();
        else if (collision->bTrigger && collision->on_trigger_function)
        {
            collision->on_trigger_function();
            collision->on_trigger_function = nullptr;
        }
    }

    for (Enemy* enemy : enemies_)
    {
        if (enable_enemy_tick) enemy->Tick(DeltaTime);
        else enemy->UpdateScreenPos();

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && CheckCollisionRecs(player_->GetCollisionRec(), enemy->GetCollisionRec()))
            enemy->health_comp_->TakeDamage(30);
    }
}

void Game::Render(const bool renderDebugColliders)
{
    Vector2 worldPos = player_->GetWorldPos();

    map_->Render(worldPos);

    player_->Render(renderDebugColliders);

    for (Enemy* enemy: enemies_)
    {
        enemy->Render();
        enemy->RenderHealth();
    }

    if (map_->IsTopValid()) map_->RenderTop(worldPos);
    map_->RenderObjects(worldPos, renderDebugColliders);

    player_->RenderHealth(Vector2(10, 10), 32);
}