#pragma once
#include <functional>

class HealthComponent
{
    const float max_health_;
    float health_;

    bool aive_;

public:
    explicit HealthComponent(float maxHealth = 100);

    void TakeDamage(float amount);
    void Heal(const float amount) { health_ += amount; }

    // Getters
    float GetHealth() const { return health_; }
    bool GetAlive() const { return aive_; }

    // std functions
    std::function<void()> on_death;
};
