#include "Game.h"

#include "../../Structs/WindowSettings.h"
#include "../Map.h"
#include "../Characters/ChildCharacters/Enemy.h"
#include "../Characters/ChildCharacters/Player.h"

Game::Game(const WindowSettings& window, Map &map, Player &player, const std::vector<Enemy> &enemies) :
    window_(window), map_(map), player_(player), enemies_(enemies)
{

}

void Game::Tick(const float DeltaTime)
{
    player_.Tick(DeltaTime);

    if (player_.GetWorldPos().x < 0 ||
    player_.GetWorldPos().y < 0 ||
    player_.GetWorldPos().x + window_.width > static_cast<float>(map_.GetTexture().width) * map_.GetScale() ||
    player_.GetWorldPos().y + window_.height > static_cast<float>(map_.GetTexture().height) * map_.GetScale()) player_.UndoMovement();

    for (Enemy & enemy: enemies_)
    {
        enemy.Tick(DeltaTime);
    }
}

void Game::Render()
{
    map_.Render(player_.GetWorldPos());

    player_.Render();
    player_.RenderHealth(Vector2(10, 10));

    for (Enemy & enemy: enemies_)
    {
        enemy.Render();
        enemy.RenderHealth();
    }
}
