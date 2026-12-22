#include "GameCharacter.h"
#include <iostream>


GameCharacter::GameCharacter()
{
	
}

GameCharacter::~GameCharacter()
{
}

GameCharacter::GameCharacter(SDL_Renderer* _renderer, std::string _imagePath, float _x, float _y, float size)
{
	SetSize(size, size);
	SetCoordinate(_x, _y);
	ImagePath = _imagePath;
	Texture = IMG_LoadTexture(_renderer, ImagePath.c_str());
	SDL_SetTextureScaleMode(Texture, SDL_SCALEMODE_NEAREST);
}

void GameCharacter::Move(float _x, float _y)
{
	//only move when you have enough stamina
	if (Stamina >= MoveCost) {
		SetPosition((_x * this->Rect.w) + this->PosX, (_y * this->Rect.h) + this->PosY);
		Stamina -= MoveCost;
	}
}

void GameCharacter::SetPosition(float _x, float _y)
{
	this->PosX = this->Rect.x = _x;
	this->PosY = this->Rect.y = _y;
	this->CoordX = this->PosX / this->Rect.w;
	this->CoordY = this->PosY / this->Rect.h;
}

void GameCharacter::SetCoordinate(int _x, int _y)
{
	this->PosX = this->Rect.x = float(_x) * this->Rect.w;
	this->PosY = this->Rect.y = float(_y) * this->Rect.h;

	this->CoordX = this->PosX / this->Rect.w;
	this->CoordY = this->PosY / this->Rect.h;
}

void GameCharacter::SetSize(float _w, float _h)
{
	this->Rect.w = _w;
	this->Rect.h = _h;
}

void GameCharacter::Initialize(SDL_Renderer* _renderer, std::string _imagePath, float _x, float _y, float size)
{
	SetSize(size, size);
	SetCoordinate(_x, _y);
	ImagePath = _imagePath;
	Texture = IMG_LoadTexture(_renderer, ImagePath.c_str());
	SDL_SetTextureScaleMode(Texture, SDL_SCALEMODE_NEAREST);
}

void GameCharacter::DefineStats(int _HP, int _power, float _stamina, float _speed)
{
	this->Power = _power;
	this->MaxHP = this->HP = _HP;
	this->Stamina = this->MaxStamina = _stamina;
	this->StaminaRecoveryRate = _speed;
}

void GameCharacter::DefineTexture(SDL_Renderer* _renderer, std::string _imagePath)
{
	ImagePath = _imagePath;
	delete Texture;
	Texture = IMG_LoadTexture(_renderer, ImagePath.c_str());
	SDL_SetTextureScaleMode(Texture, SDL_SCALEMODE_NEAREST);
}

void GameCharacter::AlterHP(int _HP)
{
	this->HP += _HP;

	if (this->HP > this->MaxHP) this->HP = this->MaxHP;

	//damaging
	if (_HP < 0) Jitter();
}

void GameCharacter::Jitter()
{
	//called when damage is taken
	CurrentJitterTime = JitterDuration;
}

void GameCharacter::Update(double deltaTime, double currentTime)
{
	//jitter management
	if (CurrentJitterTime > 0) CurrentJitterTime -= deltaTime;
	else CurrentJitterTime = 0;

	//stamina management
	Stamina += StaminaRecoveryRate * deltaTime;
	if (Stamina < 0) Stamina = 0;
	else if (Stamina > MaxStamina) Stamina = MaxStamina;
}

void GameCharacter::Draw(SDL_Renderer* _renderer, double deltaTime, double currentTime)
{

	//___________stamina______________
	SDL_FRect _staminaBar;

	_staminaBar.w = Rect.w;
	_staminaBar.h = 4;
	_staminaBar.x = Rect.x;
	_staminaBar.y = Rect.y + Rect.h + 4;

	const SDL_FRect* _staminaBarBackground = &_staminaBar;
	SDL_SetRenderDrawColor(_renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(_renderer, _staminaBarBackground);
	SDL_RenderRect(_renderer, _staminaBarBackground);

	_staminaBar.y = Rect.y + Rect.h + 2;
	_staminaBar.w = Rect.w * (Stamina / MaxStamina);
	const SDL_FRect* _staminaBarPtr = &_staminaBar;
	int _g = (Stamina < MoveCost) ? 0 : 255;
	SDL_SetRenderDrawColor(_renderer, 255, _g, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(_renderer, _staminaBarPtr);
	SDL_RenderRect(_renderer, _staminaBarPtr);


}

void GameCharacter::DefineAI(AIType _AI)
{
	this->AI = _AI;
}

