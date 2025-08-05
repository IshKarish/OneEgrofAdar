#pragma once
#include <raylib.h>

struct WindowSettings;

class Character
{
    Texture2D Texture;
    Vector2 ScreenPos{};
    Vector2 WorldPos{};
    Vector2 WorldPosLastFrame{};

    const float Scale;

    const float WalkSpeed;
    const float SprintSpeed;
    bool bIsSprinting{};

public:
    explicit Character(const Texture2D &texture, float scale = 1, float walkSpeed = 4, float sprintSpeed = 8);
    void Tick(float DeltaTime);

    void Render() const;

    void SetWorldPos(const Vector2& pos) { WorldPos = pos; }
    [[nodiscard]] Vector2 GetWorldPos() const { return WorldPos; }
    void SetScreenPos(const WindowSettings& window);
    void SetScreenPos(const Vector2& pos) { ScreenPos = pos; }
    [[nodiscard]]Rectangle GetCollisionRec(const WindowSettings& window) const;
    void UndoMovement() { WorldPos = WorldPosLastFrame; }
};
