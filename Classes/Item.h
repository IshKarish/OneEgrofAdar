#pragma once
#include <raylib.h>

class Item
{
    Texture2D Texture;
    Vector2 WorldPos;
    float Scale;

public:
    explicit Item(const Texture2D &texture, Vector2 pos = Vector2(0, 0), float scale = 1);
    void Render(Vector2 charPos) const;
    [[nodiscard]]Rectangle GetCollisionRec(const Vector2& charPos) const;
};
