#pragma once
#include "Pickup.h"
class Sword :
	public Pickup
{
	using Pickup::Pickup;
	virtual void OnPickup(GameCharacter* _character);
};

