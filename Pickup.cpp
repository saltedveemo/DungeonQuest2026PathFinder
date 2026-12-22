#include "Pickup.h"

Pickup::Pickup()
{

}

Pickup::Pickup(SDL_Renderer* _renderer, std::string _imagePath)
{
	this->Texture = IMG_LoadTexture(_renderer, _imagePath.c_str());
	SDL_SetTextureScaleMode(Texture, SDL_SCALEMODE_NEAREST);
}

Pickup::~Pickup()
{
}


void Pickup::OnPickup(GameCharacter* _character)
{
	std::cout << "Pickup has been picked up \n\n";
}