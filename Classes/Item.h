#pragma once
#include <raylib.h>
#include <string>

class Item
{
    std::string Name;
    Texture2D Texture;
    Vector2 WorldPos;
    float Scale;

public:
    explicit Item(const std::string& name, const Texture2D &texture, Vector2 pos = Vector2(0, 0), float scale = 1, bool trigger = false);

    void Render(const Vector2& charPos, bool renderDebugColliders = false, Color color = RED) const;

    [[nodiscard]]Rectangle GetCollisionRec(const Vector2& charPos) const;
    [[nodiscard]]std::string GetName() const { return Name; }

    bool bTrigger;
};
