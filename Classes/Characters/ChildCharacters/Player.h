#pragma once
#include "../BaseCharacter.h"

class Player final : public BaseCharacter
{
public:
    using BaseCharacter::BaseCharacter;

    void Tick(float DeltaTime) override;
};