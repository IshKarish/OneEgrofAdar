#include "Map.h"

#include "Object.h"
#include "raymath.h"
#include "../Characters/BaseCharacter.h"

Map::Map(const Texture2D &texture, const float scale) :
texture_(texture), top_(), scale_(scale)
{

}

Map::Map(const Texture2D &texture, const Texture2D &topTexture, float scale) :
texture_(texture), top_(topTexture), scale_(scale)
{

}


void Map::Render(const Vector2& worldPos) const
{
    DrawTextureEx(texture_, worldPos * -1, 0, scale_, WHITE);
}

void Map::RenderTop(const Vector2 &worldPos)
{
    if (IsTextureValid(top_)) DrawTextureEx(top_, worldPos * -1, 0, scale_, WHITE);
}

void Map::RenderObjects(const Vector2 &worldPos, const bool renderDebugColliders, const Color color)
{
    for (const Object* object: objects_)
    {
        if (object->visible) object->Render(worldPos, renderDebugColliders, color);
    }
}

Object* Map::CheckForCollision(const BaseCharacter& character)
{
    for (Object* object: objects_)
    {
        if (object->visible)
        {
            const bool bCollision = CheckCollisionRecs(
            character.GetCollisionRec(),
            object->GetCollisionRec(character.GetWorldPos()));

            if (bCollision)
                return object;
        }
    }

    return nullptr;
}

void Map::Clean()
{
    UnloadTexture(texture_);

    for (Object* object: objects_)
    {
        object->Clean();
        delete object;
    }
}
