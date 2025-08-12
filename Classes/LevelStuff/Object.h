#pragma once
#include <functional>
#include <raylib.h>
#include <string>

class Object
{
    std::string name_;
    Texture2D texture_;
    Vector2 world_pos_;
    float scale_;

public:
    explicit Object(const std::string& name, const Texture2D &texture, const Vector2& pos = Vector2(0, 0), float scale = 1, bool trigger = false);

    void Render(const Vector2& charPos, bool renderDebugColliders = false, Color color = RED) const;

    [[nodiscard]]Rectangle GetCollisionRec(const Vector2& charPos) const;
    [[nodiscard]]std::string GetName() const { return name_; }

    bool bTrigger;
    std::function<void()> on_trigger_function;

    bool visible;

    void Clean() { UnloadTexture(texture_); }
};
