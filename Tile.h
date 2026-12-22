#pragma once
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <map>
#include "Pickup.h"
#include <limits>
#include <string>


const static enum Direction {
	Up,
	Down,
	Left,
	Right
};

static Direction FlipDirection(Direction _direction){
	switch (_direction) {
	case Up: return Down;
	case Down: return Up;
	case Left: return Right;
	case Right: return Left;
	}
};

struct AStarData {
	float distanceFromTarget;
	float stepDistance;
	float score;
	AStarData() : distanceFromTarget(std::numeric_limits<float>::infinity()), stepDistance(1), score(-1) {}

	void SetValue(float _distFromTarget)
	{
		distanceFromTarget = _distFromTarget;
		score = distanceFromTarget + stepDistance;
	}

	void Reset()
	{
		distanceFromTarget = std::numeric_limits<float>::infinity();
		score = std::numeric_limits<float>::infinity();
	}

	std::string GetValues() {
		return "H: " + std::to_string(distanceFromTarget) + "\nG: " + std::to_string(stepDistance) + "\nF: " + std::to_string(score);
	}
};




class Tile
{

public:
	bool IsWalkable;
	SDL_Texture* Texture;
	SDL_FRect Rect;
	std::map<Direction, Tile*> Neighbour;
	Pickup* PickupItem;
	AStarData AStarValue;
	int CoordX;
	int CoordY;

	void Configure(SDL_Color& color);
	void Configure(SDL_Color& color, float x, float y, float size, SDL_Texture* texture);
	void Configure(SDL_Color& color, float x, float y, float size, SDL_Texture* texture, Pickup* _pickup);
	bool CompareColor(SDL_Color& color1, SDL_Color& color2);
	void DefineNeighbours(Tile* upTile, Tile* downTile, Tile* leftTile, Tile* rightTile);
};

