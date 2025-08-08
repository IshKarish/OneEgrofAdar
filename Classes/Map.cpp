#include "Map.h"

#include "Object.h"
#include "raymath.h"
#include "Characters/BaseCharacter.h"

Map::Map(const Texture2D &texture, const float scale) :
texture_(texture), scale_(scale)
{

}

void Map::Render(const Vector2& worldPos, const bool renderDebugColliders, const Color color) const
{
    DrawTextureEx(texture_, worldPos * -1, 0, scale_, WHITE);

    for (const Object& object: objects_)
    {
        object.Render(worldPos, renderDebugColliders, color);
    }
}

const Object* Map::CheckForCollision(const BaseCharacter& character) const
{
    for (const Object& object: objects_)
    {
        const bool bCollision = CheckCollisionRecs(character.GetCollisionRec(), object.GetCollisionRec(character.GetWorldPos()));

        if (bCollision) return &object;
    }

    return nullptr;
}
