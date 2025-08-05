#include "Character.h"
#include <raymath.h>
#include "../WindowSettings.h"

Character::Character(const Texture2D &texture, const float scale, const float walkSpeed, const float sprintSpeed) :
    Texture(texture), Scale(scale), WalkSpeed(walkSpeed), SprintSpeed(sprintSpeed)
{
    WorldPos = Vector2(0, 0);
}

void Character::Tick(float DeltaTime)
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

void Character::Render(const bool renderDebugColliders, const Color color) const
{
    if (renderDebugColliders)
    {
        const Rectangle Rec = GetCollisionRec();
        DrawRectangle(Rec.x, Rec.y, Rec.width, Rec.height, color);
    }
    else
    {
        const Rectangle Source(0, 0, static_cast<float>(Texture.width), static_cast<float>(Texture.height));
        const Rectangle Dest(ScreenPos.x, ScreenPos.y, Scale * static_cast<float>(Texture.width), Scale * static_cast<float>(Texture.height));
        DrawTexturePro(Texture, Source, Dest, Vector2(0, 0), 0, WHITE);
    }

}

void Character::SetScreenPos(const WindowSettings& window)
{
    ScreenPos = Vector2(
        static_cast<float>(window.width) / 2 - Scale * (0.5f * static_cast<float>(Texture.width)),
        static_cast<float>(window.height) / 2 - Scale * (0.5f * static_cast<float>(Texture.height))
        );
}

Rectangle Character::GetCollisionRec() const
{
    return Rectangle(
        ScreenPos.x,
        ScreenPos.y,
        static_cast<float>(Texture.width) * Scale,
        static_cast<float>(Texture.height) * Scale);
}
