#pragma once
#include <SDL3_image/SDL_image.h>
#include <string>
#include <algorithm>

const enum AIType {
	None,
	Idiot,
	AStar
};

class GameCharacter
{
public:
	GameCharacter();
	~GameCharacter();
	GameCharacter(SDL_Renderer* _renderer, std::string _imagePath, float _x, float _y, float size);

	void Move(float x, float y);
	void SetPosition(float, float);
	void SetCoordinate(int _x, int _y);
	void SetSize(float, float);
	void Initialize(SDL_Renderer* _renderer, std::string _imagePath, float _x, float _y, float size);
	void DefineStats(int _HP, int _power, float _stamina, float _speed);
	void DefineTexture(SDL_Renderer* _renderer, std::string _imagePath);
	void AlterHP(int _HP);
	void Jitter();
	void Update(double deltaTime, double currentTime);
	void Draw(SDL_Renderer* _renderer, double deltaTime, double currentTime);
	void DefineAI(AIType _AI);


	//Variables
	SDL_FRect Rect;
	SDL_Texture* Texture;
	std::string ImagePath;

	int PosX;
	int PosY;
	int CoordX;
	int CoordY;

	int MaxHP;
	int HP;
	int Power;

	float Stamina;
	float MaxStamina;
	float StaminaRecoveryRate;
	float MoveCost = 1;

	float CurrentJitterTime = 0;
	float JitterDuration = 0.3;
	float JitterAmount = 20;

	AIType AI = AIType::None;
};

