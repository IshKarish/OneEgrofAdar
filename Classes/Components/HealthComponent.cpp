#include "HealthComponent.h"

HealthComponent::HealthComponent(const float maxHealth) :
    max_health_(maxHealth), health_(maxHealth), aive_(true)
{

}

void HealthComponent::TakeDamage(const float amount)
{
    health_ -= amount;
    if (health_ <= 0)
    {
        health_ = 0;
        aive_ = false;
        if (on_death) on_death();
    }
}
