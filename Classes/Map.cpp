#include "Map.h"

#include "Character.h"
#include "Item.h"
#include "raymath.h"

Map::Map(const Texture2D &texture, const float scale) :
Texture(texture), Scale(scale)
{

}

void Map::Render(const Vector2 &worldPos) const
{
    DrawTextureEx(Texture, worldPos * -1, 0, Scale, WHITE);

    for (const Item& item: Items)
        item.Render(worldPos);
}

bool Map::CheckForCollision(const Character& character, const WindowSettings& window) const
{
    for (Item item: Items)
    {
        const bool bCollision = CheckCollisionRecs(
            character.GetCollisionRec(window),
            item.GetCollisionRec(character.GetWorldPos()));

        if (bCollision) return true;
    }

    return false;
}
