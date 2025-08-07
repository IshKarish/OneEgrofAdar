#include "BaseCharacter.h"

#include <raymath.h>
#include <string>

#include "../../Structs/WindowSettings.h"
#include "../../Classes/Components/HealthComponent.h"

BaseCharacter::BaseCharacter(const Texture2D &texture, const float scale, const float walkSpeed, const float sprintSpeed) :
    texture_(texture), scale_(scale), walk_speed_(walkSpeed), sprint_speed_(sprintSpeed)
{
    world_pos_ = Vector2(0, 0);
    world_pos_last_frame_ = world_pos_;
    is_sprinting_ = false;
    screen_pos_ = Vector2(0, 0);
    velocity_ = Vector2(0, 0);
    direction_ = 1;

    health_comp_ = new HealthComponent();
}

BaseCharacter::~BaseCharacter()
{
    delete health_comp_;
    health_comp_ = nullptr;
}

void BaseCharacter::Tick(const float DeltaTime)
{
    if (!health_comp_->GetAlive()) return;

    const float Speed = is_sprinting_ ? sprint_speed_ : walk_speed_;
    if (Vector2Length(velocity_) != 0) world_pos_ += Vector2Normalize(velocity_) * Speed;

    velocity_ = Vector2(0, 0);
}

void BaseCharacter::Render(const bool renderDebugColliders, const Color color)
{
    const Rectangle Source(0, 0, static_cast<float>(texture_.width) * direction_, static_cast<float>(texture_.height));
    const Rectangle Dest(screen_pos_.x, screen_pos_.y, scale_ * static_cast<float>(texture_.width), scale_ * static_cast<float>(texture_.height));
    DrawTexturePro(texture_, Source, Dest, Vector2(0, 0), 0, WHITE);

    if (renderDebugColliders)
    {
        const Rectangle Rec = GetCollisionRec();
        DrawRectangleLines(Rec.x, Rec.y, Rec.width, Rec.height, color);
    }
}

void BaseCharacter::RenderHealth(const Vector2 &position, const float fontSize, const Color color) const
{
    std::string HealthStr = "Health: ";
    HealthStr.append(std::to_string(health_comp_->GetHealth()), 0, 5);

    DrawText(HealthStr.c_str(), position.x, position.y, fontSize, color);
}

void BaseCharacter::RenderHealth(const float fontSize, const Color color) const
{
    std::string HealthStr = "Health: ";
    HealthStr.append(std::to_string(health_comp_->GetHealth()), 0, 5);

    DrawText(HealthStr.c_str(), screen_pos_.x, screen_pos_.y, fontSize, color);
}

void BaseCharacter::SetScreenPos(const WindowSettings& window)
{
    screen_pos_ = Vector2(
        static_cast<float>(window.width) / 2 - scale_ * (0.5f * static_cast<float>(texture_.width)),
        static_cast<float>(window.height) / 2 - scale_ * (0.5f * static_cast<float>(texture_.height))
        );
}

Rectangle BaseCharacter::GetCollisionRec() const
{
    return Rectangle(
        screen_pos_.x,
        screen_pos_.y,
        static_cast<float>(texture_.width) * scale_,
        static_cast<float>(texture_.height) * scale_);
}
