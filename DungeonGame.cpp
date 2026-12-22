#include "DungeonGame.h"

DungeonGame::DungeonGame()
{
}

DungeonGame::~DungeonGame()
{
}



#pragma region //_________Cycle_________

void DungeonGame::Awake(SDL_Renderer* _renderer)
{
	Renderer = _renderer;

	DefinePickupMap();

	GenerateDungeon();

	LoadEnvironmentTextures(_renderer);
	int _rx = SDL_rand(RoomSize-1);
	int _ry = SDL_rand(RoomSize-1);
	LoadRoom(_rx, _ry);


	//Defining characters
	this->Hero = new Player;
	this->Hero->Initialize(_renderer, heroImagePath, 5, 0, tileSize);
	this->Hero->DefineStats(10, 1, 10, 1.5);
	Characters.push_back(this->Hero);

	PlacePickupInRoom(PickupMap[SwordItemName], 1);

	SpawnBoss();
}

//Logic only function
void DungeonGame::Update(SDL_Renderer* _renderer, double _deltaTime, double _currentTime)
{
	MoveEnemies(_deltaTime);

	for (GameCharacter* c : Characters) {
		c->Update(_deltaTime, _currentTime);
	}
}

//Rendering only function
void DungeonGame::Draw(SDL_Renderer* _renderer, double _deltaTime, double _currentTime)
{
	//Tiles
	for (int y = 0; y < std::size(CurrentRoom); y++) {
		for (int x = 0; x < std::size(CurrentRoom[y]); x++) {

			//tiles
			SDL_RenderTexture(_renderer, CurrentRoom[x][y].Texture, NULL, &CurrentRoom[x][y].Rect);

			//pickups
			Pickup* _tilePickup = CurrentRoom[x][y].PickupItem;

			//sining pickup
			if (_tilePickup != nullptr) {

				SDL_FRect _refRect = CurrentRoom[x][y].Rect;

				float _yOffset = std::sin(_currentTime * 6) * 4;
				
				_refRect.y += _yOffset;

				const SDL_FRect* _pickupRect = &_refRect;

				SDL_RenderTexture(_renderer, _tilePickup->Texture, NULL, _pickupRect);
			}
		}
	}

	//Game Characters
	for (GameCharacter* c : Characters) {

		//rendering the jitter
		SDL_FRect _renderRect = c->Rect;

		_renderRect.x += c->JitterAmount * c->CurrentJitterTime * std::sin(_currentTime * 70);
		_renderRect.x = _renderRect.x;

		const SDL_FRect* _constRect = &_renderRect;

		SDL_RenderTexture(_renderer, c->Texture, NULL, _constRect);

		c->Draw(_renderer, _deltaTime, _currentTime);
	}

	//ui
	SDL_FRect _bar;

	//_______stamina_______
	_bar.w = 300;
	_bar.h = 10;
	_bar.x = 5;
	_bar.y = 50;

	const SDL_FRect* _sbgPtr = &_bar;
	SDL_SetRenderDrawColor(_renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(_renderer, _sbgPtr);
	SDL_RenderRect(_renderer, _sbgPtr);

	_bar.y = _bar.y - 4;
	_bar.w = _bar.w * (Hero->Stamina / Hero->MaxStamina);
	const SDL_FRect* _sbarPtr = &_bar;
	int _g = (Hero->Stamina < Hero->MoveCost) ? 0 : 255;
	SDL_SetRenderDrawColor(_renderer, 255, _g, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(_renderer, _sbarPtr);
	SDL_RenderRect(_renderer, _sbarPtr);

	//_______health______________
	_bar.w = 300;
	_bar.h = 20;
	_bar.x = 5;
	_bar.y = 30;

	const SDL_FRect* _hpbgPtr = &_bar;
	SDL_SetRenderDrawColor(_renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(_renderer, _hpbgPtr);
	SDL_RenderRect(_renderer, _hpbgPtr);

	_bar.y = _bar.y - 4;
	_bar.w = _bar.w * (Hero->HP / Hero->MaxHP);
	const SDL_FRect* _hpbarPtr = &_bar;
	int _r = (Hero->HP < Hero->MaxHP * 0.2) ? 255 : 0;
	_g = (Hero->HP < Hero->MaxHP * 0.2) ? 0 : 255;
	SDL_SetRenderDrawColor(_renderer, _r, _g, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect(_renderer, _hpbarPtr);
	SDL_RenderRect(_renderer, _hpbarPtr);

	DoAStar();
}

#pragma endregion




#pragma region //_________Loading Functions_________

void DungeonGame::LoadEnvironmentTextures(SDL_Renderer* _renderer)
{
	WallTexture = IMG_LoadTexture(_renderer, WallImagePath.c_str());
	SDL_SetTextureScaleMode(WallTexture, SDL_SCALEMODE_NEAREST);

	FloorTexture = IMG_LoadTexture(_renderer, FloorImagePath.c_str());
	SDL_SetTextureScaleMode(FloorTexture, SDL_SCALEMODE_NEAREST);
}

void DungeonGame::LoadRoom(int _x, int _y)
{
	int _roomID = CurrentDungeon[_x][_y];
	const char* filename = RoomPathPool[_roomID].c_str();
	SDL_Surface* surf = SDL_LoadBMP(filename);

	const SDL_PixelFormatDetails* pixelDetails = SDL_GetPixelFormatDetails(surf->format);
	const Uint8 bpp = SDL_BYTESPERPIXEL(surf->format);
	SDL_Color col;

	//configuring
	for (int y = 0; y < surf->h; y++) {
		for (int x = 0; x < surf->w; x++) {
			Uint8* pixel = static_cast<Uint8*>(surf->pixels) + y * surf->pitch + x * bpp;
			SDL_GetRGB(*reinterpret_cast<Uint32*>(pixel), pixelDetails, NULL, &col.r, &col.g,
				&col.b);
			// col now contains pixel colour at position x,y!
			// TODO, configure the tile at x/y with this colour.

			CurrentRoom[x][y].Configure(col, x, y, tileSize, FloorTexture, nullptr);
		}
	}

	//PlacePickupInRoom(PickupMap[HealthPotionItemName], MaxPickupCount);

	CurrentRoomX = _x;
	CurrentRoomY = _y;
	std::cout << "Room '" << filename << "' has been loaded at (" << CurrentRoomX << ", " << CurrentRoomY << ")\n\n";
}

bool DungeonGame::TryLoadNeighbourRoom(Direction _direction)
{
	int _x = CurrentRoomX;
	int _y = CurrentRoomY;

	switch (_direction)
	{
		case Up:	_y--; break;
		case Down:	_y++; break;
		case Left:	_x--; break;
		case Right:	_x++; break;
	}

	if (!IsInRange(_x, 0, DungeonSize - 1) || !IsInRange(_y, 0, DungeonSize - 1)) {
		std::cout << "Room at (" << _x << ", " << _y << ") is out of bounds\n\n";
		return false;
	}
	LoadRoom(_x, _y);
	PlacePickupInRoom(PickupMap[HealthPotionItemName], SDL_rand(MaxPickupCount));

	return true;
}

void DungeonGame::GenerateDungeon()
{
	std::cout << "Generate Dungeon Result:\n\n";

	for (int y = 0; y < DungeonSize; y++) {
		for (int x = 0; x < DungeonSize; x++) {
			CurrentDungeon[x][y] = rand() % (std::size(RoomPathPool));
			std::cout << CurrentDungeon[x][y];
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

#pragma endregion




//____________________Getters_________________

Tile* DungeonGame::GetNeighbourTile(int x, int y, Direction _direction)
{
	switch (_direction)
	{
	case Up:	return &CurrentRoom[x][y - 1];
		break;
	case Down:	return &CurrentRoom[x][y + 1];
		break;
	case Left:	return &CurrentRoom[x - 1][y];
		break;
	case Right:	return &CurrentRoom[x + 1][y];
		break;
	}

	return nullptr;
}

GameCharacter* DungeonGame::TryGetCharacterAtCoord(int _x, int _y)
{
	GameCharacter* _occupant = nullptr;
	for (GameCharacter* c : Characters) {
		if ((c->CoordX == _x) && (c->CoordY == _y)) return c;
	}
	
	for (Enemy* e : Enemies) {
		if ((e->CoordX == _x) && (e->CoordY == _y)) return e;
	}
	return nullptr;
}

const std::string* DungeonGame::GetRandomRoomPath()
{
	//For use when generating dungeon
	int i = rand() % RoomPathPool->length();
	return &RoomPathPool[i];
}

TargetTileContext DungeonGame::TryGetNeighbourTile(int _x, int _y, Direction _direction)
{
	//getting neighbout tile
	int _xx = _x;
	int _yy = _y;

	switch (_direction)
	{
	case Up:	_yy = _yy - 1;
		break;
	case Down:	_yy = _yy + 1;
		break;
	case Left:	_xx = _xx - 1;
		break;
	case Right:	_xx = _xx + 1;
		break;
	}

	//processing context
	Tile* _targetTile = &CurrentRoom[_xx][_yy];

	bool _outOfBounds = (!IsInRange(_xx, 0, RoomSize - 1) || !IsInRange(_yy, 0, RoomSize - 1));

	GameCharacter* _occupant = TryGetCharacterAtCoord(_xx, _yy);

	TargetTileContext result = TargetTileContext((_targetTile != nullptr) ? _targetTile : nullptr, _targetTile->IsWalkable, _outOfBounds, _direction, _occupant, _targetTile->PickupItem);
	

//	std::cout << "Target Tile Context Created for target X:" << _xx << " Y:" << _yy << std::endl;
//	std::cout << "	IsWalkable: " << result.IsWalkable << std::endl;
//	std::cout << "	IsOutOfBounds: " << result.IsOutOfBounds << std::endl;
//	std::cout << "	Direction: " << result.TargetDirection << std::endl << std::endl;
//	std::cout << "	Occupant: " << (result.Occupant != nullptr) << std::endl << std::endl;

	return result;
}

//___________________________________________



//Moves a given character :D
void DungeonGame::MoveCharacter(GameCharacter* _character, Direction _direction)
{
	int _x = _character->CoordX;
	int _y = _character->CoordY;
	TargetTileContext context = TryGetNeighbourTile(_x, _y, _direction);

	if ((context.IsWalkable) && (context.Occupant == nullptr) && (!context.IsOutOfBounds)){
		switch (_direction) {
			case Up:	_character->Move(0, -1); break;
			case Down:	_character->Move(0, 1); break;
			case Left:	_character->Move(-1, 0); break;
			case Right: _character->Move(1, 0); break;
		}
	}

	//attack
	if (context.Occupant != nullptr) {
		context.Occupant->AlterHP(-_character->Power);
	}
}

//Variation of MoveCharacter but specifically for player
//Allows for room transfer and deletion of enemies
void DungeonGame::MoveHero(Direction _direction)
{
	int _x = Hero->CoordX;
	int _y = Hero->CoordY;
	TargetTileContext context = TryGetNeighbourTile(_x, _y, _direction);

	if ((context.IsWalkable) && (context.Occupant == nullptr) && (!context.IsOutOfBounds)) {
		switch (_direction) {
			case Up:	Hero->Move(0, -1); break;
			case Down:	Hero->Move(0, 1); break;
			case Left:	Hero->Move(-1, 0); break;
			case Right: Hero->Move(1, 0); break;
		}

		if (context.PickupItem != nullptr) {
			context.PickupItem->OnPickup(Hero);
			context.TilePtr->PickupItem = nullptr;
		}
	}

	//attack
	if (context.Occupant != nullptr) {
		context.Occupant->AlterHP(-Hero->Power);
		if (context.Occupant->HP <= 0) {
			Characters.remove(context.Occupant);
		}
		Hero->Stamina -= 3;
	}

	
	if (context.IsOutOfBounds) { //Room Transfer
		bool _loaded = TryLoadNeighbourRoom(_direction);

		int xx = Hero->CoordX;
		int yy = Hero->CoordY;
		switch (_direction) {
			case Up:	yy = 9; break;
			case Down:	yy = 0; break;
			case Left:	xx = 9; break;
			case Right: xx = 0; break;
		}

		Hero->SetCoordinate(xx, yy);

		DestroyAllEnemies();
		SpawnEnemies();
	}
}



//___________Enemy Management_________
void DungeonGame::MoveEnemies(double _deltaTime)
{
	CurrentEnemyMoveCooldwn -= _deltaTime * EnemyMoveInterval;

	if (CurrentEnemyMoveCooldwn <= 0) { //move trigger
		CurrentEnemyMoveCooldwn = EnemyMoveInterval;

		//a list to see if any enemies are dead within the enemies list
		std::list<Enemy*> _nonExistentEnemies;

		for (Enemy* e : Enemies) {
			if (e->HP <= 0) 
			{
				_nonExistentEnemies.push_back(e);
			}
			else 
			{
				switch (e->AI)
				{
				case AIType::None:
					break;

				case AIType::Idiot:

					//move enemy
					{
						std::cout << "Idiot Moved\n";
						bool aw = (e->HP);
						Direction _directionPool[] = { Up, Down, Left, Right };
						int i = SDL_rand(10) % 4;
						MoveCharacter(e, _directionPool[i]);
					}
					
					break;

				case AIType::AStar:

				//	{
				//		std::cout << "AStar Moved\n";
				//		AStar(e);
				//	}
					break;
				}
			}
		}

		//removes and deletes all dead enemies (will cause an error if performed in the previous loop)
		if (_nonExistentEnemies.size() > 0) {
			for (Enemy* e : _nonExistentEnemies) {
				Enemies.remove(e);
				delete e;
				std::cout << "Enemy Removed";
			}
		}
	}
}

void DungeonGame::SpawnEnemies()
{
	for (int i = 0; i < MaxEnemyCount; i++) {
		int _sx = SDL_rand(SpawnBoundMax) + 1;
		int _sy = SDL_rand(SpawnBoundMax) + 1;

		while (!CurrentRoom[_sx][_sy].IsWalkable)
		{
			_sx = SDL_rand(SpawnBoundMax) + 1;
			_sy = SDL_rand(SpawnBoundMax) + 1;
		}

		Enemy* _newE = new Enemy;
		_newE->Initialize(Renderer, goblinImagePath, _sx, _sy, tileSize);
		_newE->DefineStats(2, 1, 1, SDL_rand(2) + 0.5);
		_newE->DefineAI(AIType::Idiot);
		Enemies.push_back(_newE);
		Characters.push_back(_newE);
	}
}

// a cpoy of SpawnEnemies but for boss only
void DungeonGame::SpawnBoss()
{
	//get random pos
	int _sx = SDL_rand(SpawnBoundMax) + 1;
	int _sy = SDL_rand(SpawnBoundMax) + 1;

	while (!CurrentRoom[_sx][_sy].IsWalkable)
	{
		_sx = SDL_rand(SpawnBoundMax) + 1;
		_sy = SDL_rand(SpawnBoundMax) + 1;
	}

	//spawn
	Enemy* _newE = new Enemy;
	_newE->Initialize(Renderer, bossImagePath, _sx, _sy, tileSize);
	_newE->DefineStats(2, 1, 1, SDL_rand(2) + 0.5);
	_newE->DefineAI(AIType::AStar);
	Enemies.push_back(_newE);
	Characters.push_back(_newE);

}

void DungeonGame::DestroyAllEnemies()
{
	for (Enemy* e : Enemies) {
		Characters.remove(e);
		delete e;
	}
	Enemies.clear();
}



//______________Pickup____________

void DungeonGame::PlacePickupInRoom(Pickup* _pickup, int _number)
{
	for (int i = 0; i < _number; i++) {

		//randomize xx and yy until tile has no pickups and is walkable

		int xx = SDL_rand(SpawnBoundMax) + 1;
		int yy = SDL_rand(SpawnBoundMax) + 1;

		do
		{
			xx = SDL_rand(SpawnBoundMax) + 1;
			yy = SDL_rand(SpawnBoundMax) + 1;
		} while (!CurrentRoom[xx][yy].IsWalkable && CurrentRoom[xx][yy].PickupItem == nullptr);

		CurrentRoom[xx][yy].PickupItem = _pickup;
		
		std::cout << "Pickup placed at (" << xx << ", " << yy << ")\n\n";
	}
}

void DungeonGame::DefinePickupMap()
{
	//instatiation of items
	PickupMap[HealthPotionItemName] = new HealthPotion(Renderer, healthPotionImagePath);
	PickupMap[SwordItemName] = new Sword(Renderer, swordImagePath);
}





//_________Utility__________
bool DungeonGame::IsInRange(float _val, float _lowerBound, float _upperBound) {
	return (_val >= _lowerBound && _val <= _upperBound);
}

void DungeonGame::DrawTextColor(float x, float y, std::string text, int r = 255, int g = 255, int b = 255, bool dropShadow = true)
{
	if (dropShadow) {
		SDL_SetRenderDrawColor(Renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
		SDL_RenderDebugText(Renderer, x + 1, y + 1, text.c_str());
	}

	SDL_SetRenderDrawColor(Renderer, r, g, b, SDL_ALPHA_OPAQUE);
	SDL_RenderDebugText(Renderer, x, y, text.c_str());
}

void DungeonGame::DrawText(float x, float y, std::string text, float size)
{
	SDL_SetRenderScale(Renderer, size, size);
	SDL_SetRenderDrawColor(Renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderDebugText(Renderer, x + 1, y + 1, text.c_str());
	 

	SDL_SetRenderDrawColor(Renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
	SDL_RenderDebugText(Renderer, x, y, text.c_str());

	SDL_SetRenderScale(Renderer, 1, 1);
}

float DungeonGame::PointDistance(float x1, float y1, float x2, float y2)
{
	float vx = (x2 - x1); // = (7 - 1) = 6
	float vy = (y2 - y1);
	return std::sqrt((vx * vx) + (vy * vy));
}

Direction DungeonGame::AStar(Enemy* _enemy)
{
	std::cout << "______________Begin AStar_____________\n\n";

	//initialization
	for (int y = 0; y < RoomSize; y++) {
		for (int x = 0; x < RoomSize; x++) {
			CurrentRoom[x][y].AStarValue.Reset();
		}
	}
	int _targetX = Hero->CoordX;
	int _targetY = Hero->CoordY;


	Tile* _startTile = &CurrentRoom[int(_enemy->CoordX)][int(_enemy->CoordY)];
	Tile* _targetTile = &CurrentRoom[_targetX][_targetY];
	Tile* _currentTile = _startTile;

	std::list<Tile*> _unExploredTiles;
	std::map<Tile*, std::map<Direction, Tile*>> _exploredTiles; 

	Direction _directions[] = {Up, Down, Left, Right};

	//____________Finding the target___________

	bool _targetFound = false;

	//find the target's position
	do {
		std::map<Direction, Tile*> _currentNeightbours;

		//find all neighbours of current tile
		for (Direction d : _directions) {
			TargetTileContext t = TryGetNeighbourTile(_currentTile->CoordX, _currentTile->CoordY, d);
			if (t.IsWalkable) _currentNeightbours[d] = t.TilePtr; //if it's walkable or not out of bounds
		}

		int _newTilesScored = 0;

		//scoring neighbour tiles
		for (std::map<Direction, Tile*>::iterator it = _currentNeightbours.begin(); it != _currentNeightbours.end(); it++) {
			Tile* t = it->second;

			if (t != nullptr) {
				if (std::isinf(t->AStarValue.score)) {
					_newTilesScored++;
					t->AStarValue.SetValue(PointDistance(t->CoordX, t->CoordY, _targetX, _targetY));

					DrawTextColor(t->Rect.x, t->Rect.y, std::to_string(t->AStarValue.score).c_str(), 255, 255, 255, true);
				}
			}
		}

		std::cout << _newTilesScored << std::endl;

		//DEAD END:((((((((((((
		if (_newTilesScored <= 0) {
			std::cout << "Dead End at (x: " << _currentTile->CoordX << " y: " << _currentTile->CoordY << ")";

			_currentTile = _startTile;
			int _unExploredRange = 4;
			int i = 0;
			for (Tile* t : _unExploredTiles) {

				if (t->AStarValue.score < _currentTile->AStarValue.score) _currentTile = t;

				if (i <= 4) break;

				i++;
			};

			std::cout << "Unexplored search: " << i << std::endl;

			continue;
		}

		_exploredTiles[_currentTile] = _currentNeightbours; // assign neighbours to the current tile
		

		//find the one with the least score and assign current tile to that 
		for (std::map<Direction, Tile*>::iterator it = _currentNeightbours.begin(); it != _currentNeightbours.end(); it++) {
			Tile* t = it->second;

			if (t != nullptr) _unExploredTiles.push_back(t);

			if ((t != nullptr) && (_currentTile->AStarValue.score > t->AStarValue.score)) _currentTile = t;
		}

		_unExploredTiles.remove(_currentTile);// the explored tile waas added in the previous loop but is removed here so it only contains unexplored tiles

	} while (_exploredTiles.find(_targetTile) == _exploredTiles.end()); // do while target isn't explored
	
	//[DEBUG] draw explored tiles
	for (std::map<Tile*, std::map<Direction, Tile*>>::iterator it = _exploredTiles.begin(); it != _exploredTiles.end(); it++) {
		Tile* t = it->first;
		DrawTextColor(t->Rect.x, t->Rect.y, std::to_string(t->AStarValue.score).c_str(), 0, 255, 0, true);
	}

	//______________________________________



	//______________TRACE BACK______________

	//initialize
	_currentTile = _targetTile;
	std::list<Direction> _pathToTarget;

	//trace back
	do
	{
		std::map<Direction, Tile*> _currentNeighbours = _exploredTiles[_currentTile];
		Tile* _nextTile = _currentTile;
		for (std::map<Direction, Tile*>::iterator it = _currentNeighbours.begin(); it != _currentNeighbours.end(); it++) {
			Tile* _nt = it->second;
			bool _isExplored = _exploredTiles.find(_nt) != _exploredTiles.end();
			bool _isHigherScore = _nt->AStarValue.score > _currentTile->AStarValue.score;

			if ((_isExplored) && (_isHigherScore)) {
				_pathToTarget.push_front(FlipDirection(it->first));
				_currentTile = _nt;
			}
		}
		
	} while (_currentTile != _startTile); //do while current tile isn't the starting tile

	//_______________________________________



	//_________[DEBUG] Print Path Result____________

	std::cout << "Path forged: " << _pathToTarget.size() << std::endl;
	for (Direction d : _pathToTarget) {
		switch (d)
		{
		case Up: std::cout << "Up, ";
			break;
		case Down: std::cout << "Down, ";
			break;
		case Left: std::cout << "Left, ";
			break;
		case Right: std::cout << "Right, ";
			break;
		}
	}

	//______________________________________

	std::cin.get();

	return Up;
}

void DungeonGame::DoAStar()
{
	//____text____
	DrawText(5, 5, "HP: " + std::to_string(Hero->HP) + " / " + std::to_string(Hero->MaxHP), 3);
	//	DrawText(5, 15, "Current Time: " + std::to_string(std::sin(_currentTime*6)), 3);


	for (Enemy* e : Enemies) {
		AStar(e);
	}
}

