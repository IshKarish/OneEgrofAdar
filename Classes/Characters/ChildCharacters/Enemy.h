#pragma once

#include "../BaseCharacter.h"

class Enemy final : public BaseCharacter
{
    BaseCharacter* target_;
    float damage_per_sec_;

public:
    explicit Enemy(const Texture2D &texture, float scale = 1, float walkSpeed = 3.5f, float sprintSpeed = 7.5f, float damagePerSec = 10);

    void Tick(float DeltaTime) override;
    void UpdateScreenPos();

    // Setters
    void SetTarget(BaseCharacter* target) { target_ = target; }
};