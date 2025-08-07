#include "Map.h"

#include "Item.h"
#include "raymath.h"
#include "Characters/BaseCharacter.h"

Map::Map(const Texture2D &texture, const float scale) :
texture_(texture), scale_(scale)
{

}

void Map::Render(const Vector2& worldPos, const bool renderDebugColliders, const Color color) const
{
    DrawTextureEx(texture_, worldPos * -1, 0, scale_, WHITE);

    for (const Item& item: items_)
    {
        item.Render(worldPos, renderDebugColliders, color);
    }
}

const Item* Map::CheckForCollision(const BaseCharacter& character) const
{
    for (const Item& i: items_)
    {
        const bool bCollision = CheckCollisionRecs(character.GetCollisionRec(), i.GetCollisionRec(character.GetWorldPos()));

        if (bCollision) return &i;
    }

    return nullptr;
}
