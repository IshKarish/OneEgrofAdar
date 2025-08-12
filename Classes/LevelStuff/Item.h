#pragma once
#include "Object.h"
#include "../Characters/ChildCharacters/Player.h"

class Item : public Object
{
public:
    explicit Item(Player& player, const std::string& name, const Texture2D& texture, float health, Vector2 pos = Vector2(0, 0), float scale = 1);
    float health_;
};
