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
    Texture2D top_;
    float scale_;
    std::vector<Object*> objects_;

public:
    explicit Map(const Texture2D& texture, float scale = 1);
    explicit Map(const Texture2D& texture, const Texture2D& topTexture, float scale = 1);

    void Render(const Vector2& worldPos) const;
    void RenderTop(const Vector2& worldPos);
    void RenderObjects(const Vector2& worldPos, bool renderDebugColliders = false, Color color = RED);

    [[nodiscard]] Object* CheckForCollision(const BaseCharacter& character);

    [[nodiscard]] Texture2D GetTexture() const { return texture_; }
    [[nodiscard]] float GetScale() const { return scale_; }

    void AddObject(Object* object) { objects_.push_back(object); }
    void Clean();

    bool IsTopValid() const { return IsTextureValid(top_); }
};
