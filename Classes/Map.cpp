#include "Map.h"

#include "Item.h"
#include "raymath.h"
#include "Characters/BaseCharacter.h"

Map::Map(const Texture2D &texture, const float scale) :
Texture(texture), Scale(scale)
{

}

void Map::Render(const Vector2& worldPos, const bool renderDebugColliders, const Color color) const
{
    DrawTextureEx(Texture, worldPos * -1, 0, Scale, WHITE);

    for (const Item& item: Items)
    {
        item.Render(worldPos, renderDebugColliders, color);
    }
}

const Item* Map::CheckForCollision(const BaseCharacter& character) const
{
    for (const Item& i: Items)
    {
        const bool bCollision = CheckCollisionRecs(character.GetCollisionRec(), i.GetCollisionRec(character.GetWorldPos()));

        if (bCollision) return &i;
    }

    return nullptr;
}
