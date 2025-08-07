#include "BaseCharacter.h"

#include "../../WindowSettings.h"

BaseCharacter::BaseCharacter(const Texture2D &texture, const float scale, const float walkSpeed, const float sprintSpeed) :
    Texture(texture), Scale(scale), WalkSpeed(walkSpeed), SprintSpeed(sprintSpeed)
{
    WorldPos = Vector2(0, 0);
    WorldPosLastFrame = WorldPos;
    bIsSprinting = false;
    ScreenPos = Vector2(0, 0);
}

void BaseCharacter::Render(const bool renderDebugColliders, const Color color) const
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

void BaseCharacter::SetScreenPos(const WindowSettings& window)
{
    ScreenPos = Vector2(
        static_cast<float>(window.Width) / 2 - Scale * (0.5f * static_cast<float>(Texture.width)),
        static_cast<float>(window.Height) / 2 - Scale * (0.5f * static_cast<float>(Texture.height))
        );
}

Rectangle BaseCharacter::GetCollisionRec() const
{
    return Rectangle(
        ScreenPos.x,
        ScreenPos.y,
        static_cast<float>(Texture.width) * Scale,
        static_cast<float>(Texture.height) * Scale);
}
