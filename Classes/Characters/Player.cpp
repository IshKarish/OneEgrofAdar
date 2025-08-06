#include "Player.h"

#include <raymath.h>

void Player::Tick(float DeltaTime)
{
    WorldPosLastFrame = WorldPos;

    Vector2 Direction(0, 0);
    if (IsKeyDown(KEY_A)) Direction.x -= 1;
    if (IsKeyDown(KEY_D)) Direction.x += 1;
    if (IsKeyDown(KEY_W)) Direction.y -= 1;
    if (IsKeyDown(KEY_S)) Direction.y += 1;

    const float Speed = IsKeyDown(KEY_LEFT_SHIFT) ? SprintSpeed : WalkSpeed;
    if (Vector2Length(Direction) != 0) WorldPos += Vector2Normalize(Direction) * Speed;
}
