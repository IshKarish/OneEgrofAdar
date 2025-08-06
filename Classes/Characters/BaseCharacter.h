#pragma once
#include <raylib.h>

struct WindowSettings;

class BaseCharacter
{
protected:
    Texture2D Texture;
    Vector2 ScreenPos;
    Vector2 WorldPos;
    Vector2 WorldPosLastFrame;

    const float Scale;

    const float WalkSpeed;
    const float SprintSpeed;
    bool bIsSprinting;

public:
    explicit BaseCharacter(const Texture2D &texture, float scale = 1, float walkSpeed = 4, float sprintSpeed = 8);
    virtual ~BaseCharacter() = default;

    void Render(bool renderDebugColliders = false, Color color = GREEN) const;

    virtual void Tick(float DeltaTime) = 0;

    void UndoMovement() { WorldPos = WorldPosLastFrame; }

    // Setters
    void SetWorldPos(const Vector2& pos) { WorldPos = pos; }
    void SetScreenPos(const WindowSettings& window);
    void SetScreenPos(const Vector2& pos) { ScreenPos = pos; }

    // Getters
    [[nodiscard]] Vector2 GetWorldPos() const { return WorldPos; }
    [[nodiscard]]Rectangle GetCollisionRec() const;
};
