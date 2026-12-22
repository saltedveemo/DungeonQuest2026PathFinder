#include "HealthPotion.h"


void HealthPotion::OnPickup(GameCharacter* _charcter)
{
	std::cout << "Health Potion picked up \n\n";

	_charcter->AlterHP(2);
}