#pragma once
#include <vector>
#include <string>

#include "../BaseCharacter.h"

class Item;

class Player final : public BaseCharacter
{
    Texture2D punch_ = LoadTexture("Resources/weapons/Punch.png");
    Rectangle punch_collision_rec_;
    float punch_rotation_;

    std::vector<Item*> inventory_;

public:
    using BaseCharacter::BaseCharacter;

    void Tick(float DeltaTime) override;
    void Render(bool renderDebugColliders = false, Color color = GREEN) override;

    void Clean() override;

    // Inventory stuff
    void AddItem(Item* item) { inventory_.push_back(item); }
    void UseItem(int index);
    void RenderInventory(const Vector2& position, const int& fontSize = 24, Color color = DARKGRAY);

    // Getters
    [[nodiscard]] Rectangle GetPunchCollisionRec() const { return punch_collision_rec_; }
};
