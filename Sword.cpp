#include "Sword.h"


void Sword::OnPickup(GameCharacter* _charcter)
{
	std::cout << "Sword picked up \n\n";

	_charcter->Power += 2;
}