#include "Enemy.h"

#include <raymath.h>
#include "../../Components/HealthComponent.h"

Enemy::Enemy(const Texture2D &texture, const float scale, const float walkSpeed, const float sprintSpeed, const float damagePerSec) : BaseCharacter(
    texture, scale, walkSpeed, sprintSpeed), target_(nullptr)
{
    damage_per_sec_ = damagePerSec;

    world_pos_ = Vector2(0, 0);
    world_pos_last_frame_ = world_pos_;
    is_sprinting_ = false;
    screen_pos_ = Vector2(0, 0);
    velocity_ = Vector2(0, 0);
    direction_ = 1;

    health_comp_ = new HealthComponent();
}

void Enemy::Tick(const float DeltaTime)
{
    velocity_ = Vector2Subtract(target_->GetScreenPos(), screen_pos_);
    if (Vector2Length(velocity_) < (current_texture_.width / 2) * scale_) velocity_ = Vector2(0, 0);

    UpdateScreenPos();

    BaseCharacter::Tick(DeltaTime);

    if (!health_comp_->GetAlive()) return;
    if (CheckCollisionRecs(GetCollisionRec(), target_->GetCollisionRec())) target_->health_comp_->TakeDamage(damage_per_sec_ * DeltaTime);
}

void Enemy::UpdateScreenPos()
{
    screen_pos_ = Vector2Subtract(world_pos_, target_->GetWorldPos());
}