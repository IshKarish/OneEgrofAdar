#pragma once
#include <raylib.h>

class HealthComponent;
struct WindowSettings;

class BaseCharacter
{
protected:
    Texture2D current_texture_;
    Texture2D alive_texture_;
    Texture2D death_texture_;

    Vector2 screen_pos_;
    Vector2 world_pos_;
    Vector2 world_pos_last_frame_;

    const float scale_;

    bool is_sprinting_;

    Vector2 velocity_;
    int direction_;

public:
    explicit BaseCharacter(const Texture2D &texture, float scale = 1, float walkSpeed = 4, float sprintSpeed = 8);
    virtual ~BaseCharacter();

    virtual void Tick(float DeltaTime);
    virtual void Render(bool renderDebugColliders = false, Color color = GREEN);
    void RenderHealth(const Vector2& position, float fontSize = 24, Color color = RED) const;
    void RenderHealth(float fontSize = 24, Color color = RED) const;

    void UndoMovement() { world_pos_ = world_pos_last_frame_; }

    virtual void Clean();

    // Setters
    void SetWorldPos(const Vector2& pos) { world_pos_ = pos; }
    void SetScreenPos(const WindowSettings& window);
    void SetScreenPos(const Vector2& pos) { screen_pos_ = pos; }

    // Getters
    [[nodiscard]] Vector2 GetWorldPos() const { return world_pos_; }
    [[nodiscard]] Vector2 GetScreenPos() const { return screen_pos_; }
    [[nodiscard]]Rectangle GetCollisionRec() const;

    // Health
    HealthComponent* health_comp_;
    void SetDeathTexture(const Texture2D& texture);

    // States
    bool visible;

    // Values
    float walk_speed_;
    float sprint_speed_;
};
