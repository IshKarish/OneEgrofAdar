#pragma once
#include "../BaseCharacter.h"

class Player final : public BaseCharacter
{
    Texture2D punch_ = LoadTexture("Resources/weapons/Punch.png");
    Rectangle punch_collision_rec_;
    float punch_rotation_;

public:
    using BaseCharacter::BaseCharacter;

    void Tick(float DeltaTime) override;
    void Render(bool renderDebugColliders = false, Color color = GREEN) override;

    void Clean() override;

    // Getters
    [[nodiscard]] Rectangle GetPunchCollisionRec() const { return punch_collision_rec_; }
};