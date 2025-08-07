#pragma once
#include "../BaseCharacter.h"

class Enemy final : public BaseCharacter
{
    BaseCharacter* Target;

public:
    using BaseCharacter::BaseCharacter;

    void Tick(float DeltaTime) override;

    // Setters
    void SetTarget(BaseCharacter* target) { Target = target; }
};