#pragma once
#include <string>
#include <iostream>
#include "GameCharacter.h"


class Pickup
{
public:
	Pickup();
	Pickup(SDL_Renderer* _renderer, std::string _imagePath);
	~Pickup();

	SDL_Texture* Texture;
	virtual void OnPickup(GameCharacter* _character);
};

