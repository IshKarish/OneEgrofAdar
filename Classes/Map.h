#pragma once
#include <raylib.h>
#include <vector>

class BaseCharacter;
struct WindowSettings;
class Item;

class Map
{
    Texture2D Texture;
    float Scale;
    std::pmr::vector<Item> Items;

public:
    explicit Map(const Texture2D& texture, float scale = 1);

    void Render(const Vector2& worldPos, bool renderDebugColliders = false, Color color = RED) const;
    [[nodiscard]] const Item* CheckForCollision(const BaseCharacter& character) const;

    [[nodiscard]] Texture2D GetTexture() const { return Texture; }
    [[nodiscard]] float GetScale() const { return Scale; }
    void AddItem(const Item& item) { Items.push_back(item); }
};
