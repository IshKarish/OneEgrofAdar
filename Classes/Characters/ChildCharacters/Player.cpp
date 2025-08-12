#include "Player.h"

#include "../../Components/HealthComponent.h"
#include "../../LevelStuff/Item.h"

void Player::Tick(const float DeltaTime)
{
    if (!health_comp_->GetAlive()) return;

    world_pos_last_frame_ = world_pos_;

    if (IsKeyDown(KEY_A)) velocity_.x -= 1;
    if (IsKeyDown(KEY_D)) velocity_.x += 1;
    if (IsKeyDown(KEY_W)) velocity_.y -= 1;
    if (IsKeyDown(KEY_S)) velocity_.y += 1;

    direction_ = velocity_.x != 0 ? velocity_.x : direction_;
    is_sprinting_ = IsKeyDown(KEY_LEFT_SHIFT);

    BaseCharacter::Tick(DeltaTime);
}

void Player::Render(const bool renderDebugColliders, const Color color)
{
    BaseCharacter::Render(renderDebugColliders, color);

    Vector2 Origin;
    Vector2 Offset;

    if (direction_ > 0)
    {
        punch_rotation_ = IsMouseButtonDown(MOUSE_LEFT_BUTTON) ? 0 : -35;
        Origin = Vector2(0, punch_.height * scale_);
        Offset = Vector2(115, 155);
        punch_collision_rec_ = Rectangle(
            screen_pos_.x + Offset.x,
            screen_pos_.y + Offset.y - punch_.height * scale_,
            punch_.width * scale_,
            punch_.height * scale_);
    }
    else
    {
        punch_rotation_ = IsMouseButtonDown(MOUSE_LEFT_BUTTON) ? 0 : 35;
        Origin = Vector2(punch_.width * scale_, punch_.height * scale_);
        Offset = Vector2(75, 155);
        punch_collision_rec_ = Rectangle(
            screen_pos_.x + Offset.x - punch_.width * scale_,
            screen_pos_.y + Offset.y - punch_.height * scale_,
            punch_.width * scale_,
            punch_.height * scale_);
    }

    const Rectangle Source(0, 0, static_cast<float>(punch_.width) * direction_, static_cast<float>(punch_.height));
    const Rectangle Dest(screen_pos_.x + Offset.x, screen_pos_.y + Offset.y, punch_.width * scale_, punch_.height * scale_);
    DrawTexturePro(punch_, Source, Dest, Origin, punch_rotation_, WHITE);

    if (renderDebugColliders) DrawRectangleLines(punch_collision_rec_.x, punch_collision_rec_.y, punch_collision_rec_.width, punch_collision_rec_.height, color);
}

void Player::Clean()
{
    BaseCharacter::Clean();
    UnloadTexture(punch_);
}

void Player::UseItem(const int index)
{
    if (index >= static_cast<int>(inventory_.size())) return;

    health_comp_->Heal(inventory_.at(index)->health_);
    inventory_.erase(inventory_.begin() + index);
}

void Player::RenderInventory(const Vector2& position, const int& fontSize, const Color color)
{
    std::string InventoryStr = "";
    for (int i = 0; i < inventory_.size(); ++i)
    {
        Item* current_item = inventory_.at(i);

        InventoryStr.append(std::to_string(i + 1));
        InventoryStr.append(". ");
        InventoryStr.append(current_item->GetName());
        InventoryStr.append(" (Heals you by ");
        InventoryStr.append(std::to_string(current_item->health_), 0, 5);
        InventoryStr.append(").");

        InventoryStr.append("\n");
    }

    if (InventoryStr != "") DrawText(InventoryStr.c_str(), position.x, position.y, fontSize, color);
    else DrawText("You have nothing lol", position.x, position.y, fontSize, color);
}
