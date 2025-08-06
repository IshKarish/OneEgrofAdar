#include "Item.h"
#include "raymath.h"

Item::Item(const std::string& name, const Texture2D &texture, const Vector2 pos, const float scale, const bool trigger) : Name(name),
    Texture(texture), WorldPos(pos), Scale(scale), bTrigger(trigger)
{
}

void Item::Render(const Vector2& charPos, const bool renderDebugColliders, const Color color) const
{
    if (renderDebugColliders)
    {
        const Rectangle Rec = GetCollisionRec(charPos);
        DrawRectangle(Rec.x, Rec.y, Rec.width, Rec.height, color);
    }
    else
    {
        const Vector2 ScreenPos(WorldPos - charPos);
        DrawTextureEx(Texture, ScreenPos, 0, Scale, WHITE);
    }
}

Rectangle Item::GetCollisionRec(const Vector2 &charPos) const
{
    const Vector2 ScreenPos(WorldPos - charPos);
    return Rectangle(
        ScreenPos.x,
        ScreenPos.y,
        static_cast<float>(Texture.width) * Scale,
        static_cast<float>(Texture.height) * Scale);
}
