#include "Item.h"

Item::Item(Player &player, const std::string &name, const Texture2D &texture, const float health, const Vector2 pos, const float scale) :
    Object(name, texture, pos, scale, true), health_(health)
{
    on_trigger_function = [&player, this]
    {
        player.AddItem(this);
        visible = false;
    };
}