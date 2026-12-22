#pragma once
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "Player.h"
#include "Enemy.h"
#include "GameCharacter.h"
#include "Tile.h"
#include <list>
#include <map>
#include <iterator>
#include <cmath>
#include "Pickup.h"
#include "HealthPotion.h"
#include "Sword.h"



const static std::string heroImagePath		= "Sprites/Hero_no_sword.png";
const static std::string heroArmedImagePath		= "Sprites/Hero_sword.png";
const static std::string healthPotionImagePath		= "Sprites/Pickup_Health.png";
const static std::string swordImagePath		= "Sprites/Pickup_Sword.png";
const static std::string goblinImagePath	= "Sprites/Enemy_orc_red.png";
const static std::string bossImagePath		= "Sprites/Enemy_orc_purple.png";
const static std::string WallImagePath		= "Sprites/Tile_Grey_base.bmp";
const static std::string FloorImagePath		= "Sprites/Tile_carpet_base.bmp";

const static int RoomSize = 10;
const static int DungeonSize = 10;

const static std::string RoomPathPool[] = { "Data/Rooms/Room05.bmp", "Data/Rooms/Room05.bmp" };// , "Data/Rooms/Room03.bmp", "Data/Rooms/Room04.bmp", "Data/Rooms/Room05.bmp"};

struct TargetTileContext {
	bool IsWalkable;
	bool IsOutOfBounds;
	Direction TargetDirection;
	GameCharacter* Occupant = nullptr;
	Tile* TilePtr;
	Pickup* PickupItem;

	TargetTileContext() {};
	TargetTileContext(Tile* _tile, bool _isWalkable, bool _isOutOfBounds, Direction _direction, GameCharacter* _occupant, Pickup* _pickup) : 
		TilePtr(_tile), IsWalkable(_isWalkable), IsOutOfBounds(_isOutOfBounds), TargetDirection(_direction), Occupant(_occupant),  PickupItem(_pickup)
	{}
};

struct Position {
	int x;
	int y;
	Position() : x(0), y(0) {}
	Position(int _x, int _y) : x(_x), y(_y) {}
};




class DungeonGame
{
public:
	DungeonGame();
	~DungeonGame();
	void Awake(SDL_Renderer*);
	void Update(SDL_Renderer* _renderer, double _deltaTime, double _currentTime);
	void Draw(SDL_Renderer* _renderer, double _deltaTime, double _currentTime);

	void LoadEnvironmentTextures(SDL_Renderer*);
	void LoadRoom(int _x, int _y);
	bool TryLoadNeighbourRoom(Direction _direction);
//	void LoadRoom(const char* filename);
	void GenerateDungeon();

	Tile* GetNeighbourTile(int x, int y, Direction _direction);
	GameCharacter* TryGetCharacterAtCoord(int _x, int _y);
	const static std::string* GetRandomRoomPath();

	TargetTileContext TryGetNeighbourTile(int _x, int _y, Direction _direction);

	void MoveCharacter(GameCharacter* _character, Direction _direction);
	void MoveHero(Direction _direction);

	void MoveEnemies(double _deltaTime);
	void SpawnEnemies();
	void SpawnBoss();
	void DestroyAllEnemies();

	void PlacePickupInRoom(Pickup* _pickup, int _number);
	void DefinePickupMap();

	//Utility
	bool IsInRange(float _val, float _lowerBound, float _upperBound);
	void DrawTextColor(float x, float y, std::string text, int r, int g, int b, bool dropShadow);
	void DrawText(float x, float y, std::string text, float size);
	float PointDistance(float x1, float y1, float x2, float y2);

	Direction AStar(Enemy* _enemy);
	void DoAStar();

	SDL_Renderer* Renderer;

	Tile CurrentRoom[RoomSize][RoomSize];
	int CurrentDungeon[DungeonSize][DungeonSize];

	int CurrentRoomX;
	int CurrentRoomY;

	Player* Hero;
	Enemy* Goblin;

	float tileSize = 100;

	SDL_Texture* WallTexture;
	SDL_Texture* FloorTexture;

	std::list<GameCharacter*> Characters;
	std::list<Enemy*> Enemies;

	int MaxPickupCount = 3;
	std::map<std::string, Pickup*> PickupMap;

	std::string HealthPotionItemName = "Health Potion";
	std::string SwordItemName = "Sword";

	float CurrentEnemyMoveCooldwn = 0;
	float EnemyMoveInterval = 0.2;
	int MaxEnemyCount = 3;

	int SpawnBoundMin = 1;
	int SpawnBoundMax = 7;
	
private:

};

