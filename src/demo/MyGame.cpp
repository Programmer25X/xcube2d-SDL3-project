#include "MyGame.h"


// ======================================================================================= //
// ======================== Player Class for the GAME DEMO =============================== //
// ======================================================================================= //

Player::Player()
{
}

Player::Player(const Vector2f& pStartPosition, const std::string& pfilePath, const std::shared_ptr<GFX> pGFX, const Vector2i& pSpriteSize)
{
	_currentPosition = pStartPosition;
	_spriteSize = pSpriteSize; 
	createTexture(pfilePath, pGFX); // Creating and assigning player character texture
}

Player::~Player()
{
	if (_texture != nullptr)
	{
		SDL_DestroyTexture(_texture);
		_texture = nullptr;
	}
}

const Vector2f Player::getCurrentPosition() const { return _currentPosition; }

const Vector2i Player::getSpriteSize() const { return _spriteSize; }

const float Player::getHealth() const { return _health; }

const float Player::getIsAlive() const { return _isAlive; }

void Player::setCurrentPositionX(const float pX) { _currentPosition.x += pX; }

void Player::setCurrentPositionY(const float pY) { _currentPosition.y += pY; }

void Player::setHealth(const float pHealth) { _health = pHealth; }

void Player::setIsAlive(const bool pIsAlive) { _isAlive = pIsAlive; }


void Player::createTexture(const std::string& pFilePath, const std::shared_ptr<GFX> pGFX)
{
	if (pGFX == nullptr)
	{
		printf("\nGAME ERROR:: GRAPHICS SYSTEM NULL\n");
		return;
	}

	// A reference to the file path for the texture that is to be cached 
	SDL_Texture* createdTexture = nullptr;
	SDL_Surface* textureSurface = IMG_Load(pFilePath.c_str()); // Creates the surface by loading the specified image file

	//
	if (textureSurface == nullptr) // Checks if the created surface is null
	{
		printf("\nGAME ERROR:: CREATED PLAYER CHARACTER SURFACE NULL\n");
		return;
	}

	createdTexture = pGFX->createTextureFromSurface(textureSurface); // Creates the new texture to be cached by using the created surface
	SDL_DestroySurface(textureSurface); // Destroys the SDL_Surface used to create the texture
	textureSurface = nullptr;


	if (createdTexture == nullptr)
	{
		printf("\nGAME ERROR:: CREATED PLAYER CHARACTER TEXTURE NULL\n");
		return;
	}

	_texture = createdTexture;
}


void Player::render(const std::shared_ptr<GFX> pGFX)
{
	if (!_isRendering) return;
	if (!_isAlive) return;

	if (pGFX == nullptr)
	{
		printf("\nGAME ERROR:: GRAPHICS SYSTEM NULL\n");
		_isRendering = false;
		return;
	}

	if (_texture == nullptr)
	{
		printf("\nGAME ERROR:: CREATED PLAYER CHARACTER TEXTURE NULL\n");
		_isRendering = false;
		return;
	}

	const SDL_Rect RECT = { (int)_currentPosition.x, (int)_currentPosition.y, (int)_spriteSize.x, (int)_spriteSize.y };
	pGFX->drawTexture(_texture, &RECT, SDL_FLIP_NONE);  // Draws the player character's assigned texture 

}




// ======================================================================================= //
// ======================== MyGame Class for the GAME DEMO =============================== //
// ======================================================================================= //

MyGame::MyGame() : AbstractGame(), _score(0), lives(3), _numberOfAsteroids(8), _isGameCompleted(false), _colllisonBox(5, 5, 64, 30) {
	TTF_Font* font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
	gfx->useFont(font);
	gfx->setVerticalSync(true); 

	createGameObjects(); 
}

MyGame::~MyGame() 
{
	if (_playerCharacter != nullptr)
	{
		delete _playerCharacter;
		_playerCharacter = nullptr; 
	}
}

void MyGame::handleKeyEvents() {
	int speed = 3;

	if (eventSystem->isPressed(Key::W)) {
		_velocity.y = -speed;
	}

	if (eventSystem->isPressed(Key::S)) {
		_velocity.y = speed;
	}

	if (eventSystem->isPressed(Key::A)) {
		_velocity.x = -speed;
	}

	if (eventSystem->isPressed(Key::D)) {
		_velocity.x = speed;
	}

	if (eventSystem->isPressed(Mouse::BTN_LEFT))
	{
		_damageObjects = { Vector2f(eventSystem->getMousePos().x, eventSystem->getMousePos().y) };
	}
}

void MyGame::update() 
{
	if (_isGameCompleted) return; 

	_playerCharacter->setCurrentPositionX(_velocity.x);
	_playerCharacter->setCurrentPositionY(_velocity.y);

	_colllisonBox.x = _playerCharacter->getCurrentPosition().x;
	_colllisonBox.y = _playerCharacter->getCurrentPosition().y;

	for (auto& rock : _spaceRocks) {
		if (rock->isAlive && _colllisonBox.contains(rock->position)) 
		{
			_score += 200;
			rock->isAlive = false;
			_numberOfAsteroids--;
		}
	}

	if (_numberOfAsteroids == 0 || !_playerCharacter->getIsAlive()) _isGameCompleted = true;

	detectGameAIDamageCollisons(_damageObjects);
	mySystem->updateGameAI(Vector2f(_colllisonBox.x, _colllisonBox.y));

	_velocity.x = 0;
	_velocity.y = 0;
}

void MyGame::render() 
{
	renderBackground();

	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawRect(_colllisonBox);

	renderSpaceRocks("res/images/pixil-frame-051-27.png"); 
	mySystem->renderGameAI(gfx);
	if (_playerCharacter != nullptr) _playerCharacter->render(gfx);

}

void MyGame::renderUI() {
	gfx->setDrawColor(SDL_COLOR_AQUA);
	std::string scoreStr = std::to_string(_score);
	gfx->drawText(scoreStr, 780 - scoreStr.length() * 50, 25);

	if (_isGameCompleted)
	{
		if (_playerCharacter->getIsAlive())
		{
			gfx->drawText("YOU WON", 250, 500);
		}
		else
		{
			gfx->drawText("YOU LOST", 250, 500);
		}
	}
}


void MyGame::renderBackground()
{
	const std::string FILE_PATH = "res/images/backgroundSpace_01.1.png";
	SDL_Texture* backgroundTexture = nullptr;
	SDL_Surface* textureSurface = nullptr;

	textureSurface = IMG_Load(FILE_PATH.c_str()); // Creates the surface by loading the specified image file

	if (textureSurface != nullptr)
	{
		backgroundTexture = gfx->createTextureFromSurface(textureSurface); // Creates the new texture to be cached b using the created surface
		SDL_DestroySurface(textureSurface); // Destroys the SDL_Surface used to create the texture
		textureSurface = nullptr;
	}

	if (backgroundTexture != nullptr)
	{
		const SDL_Rect RECT = { 0, 0, gfx->getMaximumWindowSize().w, gfx->getMaximumWindowSize().h };
		gfx->drawTexture(backgroundTexture, &RECT, SDL_FLIP_NONE);  // Draws the texture
		SDL_DestroyTexture(backgroundTexture);
		backgroundTexture = nullptr;
	}
}

void MyGame::detectGameAIDamageCollisons(std::vector<Vector2f>& pDamageObjectPositions)
{
	if (pDamageObjectPositions.empty()) return;

	for (AI* aiEntity : mySystem->getAIEntities())
	{
		if (aiEntity != nullptr)
		{
			if (aiEntity->getIsAlive())
			{
				const SDL_FRect AI_RECT = { aiEntity->getCurrentPosition().x, aiEntity->getCurrentPosition().y, aiEntity->getSpriteSize().x, aiEntity->getSpriteSize().y };

				for (const Vector2f& DAMAGE_OBJECT : pDamageObjectPositions)
				{
					const SDL_FRect DAMAGE_OBJECT_RECT = { DAMAGE_OBJECT.x, DAMAGE_OBJECT.y, 32.0f, 32.0f };

					if (SDL_HasRectIntersectionFloat(&AI_RECT, &DAMAGE_OBJECT_RECT))
					{
						aiEntity->setCurrentHealth(aiEntity->getCurrentHealth() - 2.0f);

						if (aiEntity->getCurrentHealth() <= 0.0f)
						{
							aiEntity->setIsAlive(false);
						}
					}
				}

				if (_playerCharacter->getIsAlive())
				{
					const SDL_FRect PLAYER_CHARACTER_RECT = { _playerCharacter->getCurrentPosition().x, _playerCharacter->getCurrentPosition().y, _playerCharacter->getSpriteSize().x, _playerCharacter->getSpriteSize().y };

					if (SDL_HasRectIntersectionFloat(&AI_RECT, &PLAYER_CHARACTER_RECT))
					{
						_playerCharacter->setHealth(_playerCharacter->getHealth() - 2.0f);
						std::cout << _playerCharacter->getHealth() << std::endl;;

						if (_playerCharacter->getHealth() <= 0.0f)
						{
							_playerCharacter->setIsAlive(false);
							return;
						}
					}
				}
			}
		}
	}

}

void MyGame::renderSpaceRocks(const std::string& pFilePath)
{
	for (const auto& rock : _spaceRocks)
	{
		if (rock != nullptr)
		{
			if (rock->isAlive)
			{
				SDL_Texture* createdTexture = nullptr;
				SDL_Surface* textureSurface = IMG_Load(pFilePath.c_str()); // Creates the surface by loading the specified image file

				if (textureSurface != nullptr) // Checks if the created surface is null
				{
					createdTexture = gfx->createTextureFromSurface(textureSurface); // Creates the new texture to be cached by using the created surface
					SDL_DestroySurface(textureSurface); // Destroys the SDL_Surface used to create the texture
					textureSurface = nullptr;

					if (createdTexture != nullptr)
					{
						const SDL_Rect RECT = { rock->position.x, rock->position.y, rock->width, rock->height};
						gfx->drawTexture(createdTexture, &RECT, SDL_FLIP_NONE);  // Draws the texture
						SDL_DestroyTexture(createdTexture);
						createdTexture = nullptr;
					}
					else
					{
						printf("\nGAME ERROR:: CREATED SPACE ROCK TEXTURE NULL\n");
					}
				}
				else
				{
					printf("\nGAME ERROR:: CREATED SPACE ROCK SURAFACE NULL\n");
				}
			}
		}
		else
		{
			printf("\nGAME ERROR:: SPACE ROCK NULL\n");
		}
	}
}

void MyGame::createGameObjects()
{
	// Space Rocks
	for (int i = 0; i < _numberOfAsteroids; i++) {
		std::shared_ptr<SpaceRocks> spaceRock = std::make_shared<SpaceRocks>();
		spaceRock->isAlive = true;
		spaceRock->position = Point2(getRandom(0, 750), getRandom(0, 550));
		_spaceRocks.push_back(spaceRock);
	}

	// Player Character
	_playerCharacter = new (std::nothrow) Player(Vector2f({ 10.0f, 10.0f }), "res/images/purple_ufo.png", gfx, Vector2i(64, 20));

	// AI entities 
	std::vector<Vector2f> aiPosition1 = { Vector2f(200, 50), Vector2f(700, 100) };
	std::vector<Vector2f> aiPosition2 = { Vector2f(100, 50) };

	std::vector<Vector2f> aiWaypoints1 = { Vector2f(500, 50), Vector2f(500, 300), Vector2f(400, 300), Vector2f(400, 50) };
	std::vector<Vector2f> aiWaypoints2 = { Vector2f(600, 100), Vector2f(600, 500), Vector2f(300, 500), Vector2f(300, 100) };

	//std::vector<std::string> aiTextures = { { "res/images/red_ufo.png" },{"res/images/purple_ufo.png"}};
	std::vector<std::string> aiTextures = { { "res/images/IDLE.png" } };
	mySystem->addTextures(aiTextures, gfx);

	mySystem->createGameAI(2, aiPosition1, Vector2f(_colllisonBox.x, _colllisonBox.y), aiWaypoints1, 0, Vector2i(32, 32));
	mySystem->createGameAI(1, aiPosition2, Vector2f(_colllisonBox.x, _colllisonBox.y), aiWaypoints2, 0, Vector2i(32, 32));

	mySystem->displayGameAIInformation();
}


