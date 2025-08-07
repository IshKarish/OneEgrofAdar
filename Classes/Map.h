#pragma once
#include <raylib.h>
#include <vector>

class BaseCharacter;
struct WindowSettings;
class Item;

class Map
{
    Texture2D texture_;
    float scale_;
    std::vector<Item> items_;

public:
    explicit Map(const Texture2D& texture, float scale = 1);

    void Render(const Vector2& worldPos, bool renderDebugColliders = false, Color color = RED) const;
    [[nodiscard]] const Item* CheckForCollision(const BaseCharacter& character) const;

    [[nodiscard]] Texture2D GetTexture() const { return texture_; }
    [[nodiscard]] float GetScale() const { return scale_; }
    void AddItem(const Item& item) { items_.push_back(item); }
};
