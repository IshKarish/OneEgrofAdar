#include "Item.h"
#include "raymath.h"

Item::Item(const Texture2D &texture, const Vector2 pos, const float scale) :
    Texture(texture), WorldPos(pos), Scale(scale)
{

}

void Item::Render(const Vector2 charPos) const
{
    const Vector2 ScreenPos(WorldPos - charPos);
    DrawTextureEx(Texture, ScreenPos, 0, Scale, WHITE);
}

Rectangle Item::GetCollisionRec(const Vector2 &charPos) const
{
    const Vector2 ScreenPos(WorldPos - charPos);
    return Rectangle(
        ScreenPos.x,
        ScreenPos.y,
        Texture.width * Scale,
        Texture.height * Scale);
}
