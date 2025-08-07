#include "Enemy.h"

#include <raymath.h>

void Enemy::Tick(float DeltaTime)
{
    ScreenPos = Vector2Subtract(WorldPos, Target->GetWorldPos());
}
