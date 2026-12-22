#pragma once
#include "Pickup.h"
class HealthPotion :
    public Pickup
{
public:
    using Pickup::Pickup;
    virtual void OnPickup(GameCharacter* _character);
};

