#include "Object.h"
#include "raymath.h"

Object::Object(const std::string& name, const Texture2D &texture, const Vector2& pos, const float scale, const bool trigger) : name_(name),
    texture_(texture), world_pos_(pos), scale_(scale), bTrigger(trigger), visible(true)
{

}

void Object::Render(const Vector2& charPos, const bool renderDebugColliders, const Color color) const
{
    const Vector2 ScreenPos(world_pos_ - charPos);
    DrawTextureEx(texture_, ScreenPos, 0, scale_, WHITE);

    if (renderDebugColliders)
    {
        const Rectangle Rec = GetCollisionRec(charPos);
        DrawRectangleLines(Rec.x, Rec.y, Rec.width, Rec.height, color);
    }
}

Rectangle Object::GetCollisionRec(const Vector2 &charPos) const
{
    const Vector2 ScreenPos(world_pos_ - charPos);
    return Rectangle(
        ScreenPos.x,
        ScreenPos.y,
        static_cast<float>(texture_.width) * scale_,
        static_cast<float>(texture_.height) * scale_);
}
