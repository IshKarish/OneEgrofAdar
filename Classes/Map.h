#pragma once

#include <raylib.h>
#include <vector>
#include "Object.h"

class BaseCharacter;
struct WindowSettings;
class Object;

class Map
{
    Texture2D texture_;
    float scale_;
    std::vector<Object> objects_;

public:
    explicit Map(const Texture2D& texture, float scale = 1);

    void Render(const Vector2& worldPos, bool renderDebugColliders = false, Color color = RED) const;
    [[nodiscard]] const Object* CheckForCollision(const BaseCharacter& character) const;

    [[nodiscard]] Texture2D GetTexture() const { return texture_; }
    [[nodiscard]] float GetScale() const { return scale_; }
    void AddObject(const Object& object) { objects_.push_back(object); }
};
