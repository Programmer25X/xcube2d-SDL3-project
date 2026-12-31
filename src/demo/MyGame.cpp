#include "MyGame.h"
#include "../engine/Timer.h"


// ======================================================================================= //
// ======================== GameObject Class for the GAME DEMO =========================== //
// ======================================================================================= //

void GameObject::setCurrentPositionX(const float pX) { _currentPosition.x = pX; }

void GameObject::setCurrentPositionY(const float pY) { _currentPosition.y = pY; }

const Vector2f GameObject::getCurrentPosition() const { return _currentPosition; }

const Vector2i GameObject::getSpriteSize() const { return _spriteSize; }

void GameObject::createTexture(const std::string& pFilePath, const std::shared_ptr<GFX> pGFX)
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
		printf("\nGAME ERROR:: CREATED GAMEOBJECT SURFACE NULL\n");
		return;
	}

	createdTexture = pGFX->createTextureFromSurface(textureSurface); // Creates the new texture to be cached by using the created surface
	SDL_DestroySurface(textureSurface); // Destroys the SDL_Surface used to create the texture
	textureSurface = nullptr;


	if (createdTexture == nullptr)
	{
		printf("\nGAME ERROR:: CREATED GAMEOBJECT TEXTURE NULL\n");
		return;
	}

	_texture = createdTexture;
}

void GameObject::render(const std::shared_ptr<GFX> pGFX)
{
	if (!_isRendering) return;

	if (pGFX == nullptr)
	{
		printf("\nGAME ERROR:: GRAPHICS SYSTEM NULL\n");
		_isRendering = false;
		return;
	}

	if (_texture == nullptr)
	{
		printf("\nGAME ERROR:: CREATED GAMEOBJECT  TEXTURE NULL\n");
		_isRendering = false;
		return;
	}

	const SDL_Rect RECT = { (int)_currentPosition.x, (int)_currentPosition.y, (int)_spriteSize.x, (int)_spriteSize.y };
	pGFX->drawTexture(_texture, &RECT, SDL_FLIP_NONE);  // Draws the gameobject's assigned texture 
}


// ======================================================================================= //
// ======================== Reticle Class for the GAME DEMO ============================== //
// ======================================================================================= //

Reticle::Reticle(const Vector2f& pStartPosition, const std::string& pfilePath, const std::shared_ptr<GFX> pGFX, const Vector2i& pSpriteSize)
{
	_currentPosition = pStartPosition;
	_spriteSize = pSpriteSize;
	createTexture(pfilePath, pGFX); // Creating and assigning player character texture
}

Reticle::~Reticle()
{
	if (_texture != nullptr)
	{
		SDL_DestroyTexture(_texture);
		_texture = nullptr;
	}
}

// ======================================================================================= //
// ======================== Player Class for the GAME DEMO =============================== //
// ======================================================================================= //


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

const float Player::getHealth() const { return _health; }

const float Player::getIsAlive() const { return _isAlive; }

void Player::setHealth(const float pHealth) { _health = pHealth; }

void Player::setIsAlive(const bool pIsAlive) { _isAlive = pIsAlive; }

void Player::render(const std::shared_ptr<GFX> pGFX)
{
	if (!_isRendering) return;

	if (pGFX == nullptr)
	{
		printf("\nGAME ERROR:: GRAPHICS SYSTEM NULL\n");
		_isRendering = false;
		return;
	}

	if (_texture == nullptr)
	{
		printf("\nGAME ERROR:: CREATED GAMEOBJECT  TEXTURE NULL\n");
		_isRendering = false;
		return;
	}

	const SDL_Rect RECT = { (int)_currentPosition.x, (int)_currentPosition.y, (int)_spriteSize.x, (int)_spriteSize.y };
	pGFX->drawTexture(_texture, &RECT, SDL_FLIP_NONE);  // Draws the gameobject's assigned texture 


	SDL_Rect hpBar({ 0, 0, 0, 0 });
	SDL_Color hpBarColour = { 0, 255, 0, 0 };
	hpBar.w = _spriteSize.x * _health / 100.0f;
	hpBar.x = _currentPosition.x;
	hpBar.y = _currentPosition.y - 10.0f;

	if (_health > _maxHealth * 0.5f) hpBarColour = { 0, 255, 0, 255 }; // Green
	else if (_health <= _maxHealth * 0.5f && _health > _maxHealth * 0.25f) hpBarColour = { 255, 255, 0, 255 }; // Amber/Yellow
	else hpBarColour = { 255, 0, 0, 255 }; // Red

	pGFX->drawRect(&hpBar, hpBarColour);

}


// ======================================================================================= //
// ======================== MyGame Class for the GAME DEMO =============================== //
// ======================================================================================= //

MyGame::MyGame() : AbstractGame(), _maxNumberOfAsteriods(8), _numberOfAsteroids(8), _isGameCompleted(false), _isReplaying(false), _colllisonBox(5, 5, 64, 30) 
{
	TTF_Font* font = ResourceManager::loadFont("res/fonts/Press_Start_2P/PressStart2P-Regular.ttf", 24);
	MIX_Audio* backgroundMusic = ResourceManager::loadMP3("res/audio/149069__burning-mir__resonating-very-far-away.mp3");

	gfx->useFont(font);
	gfx->setVerticalSync(true); 
	sfx->playMP3(backgroundMusic, -1); 

	createGameObjects(); 
}

MyGame::~MyGame() 
{
	deleteGameObjects(); 
}

void MyGame::handleKeyEvents() 
{
	const unsigned int SPEED = 7;

	if (!_isGameCompleted)
	{
		if (gfx != nullptr)
		{
			if (eventSystem->isPressed(Key::W))
			{
				if (_playerCharacter->getCurrentPosition().y > _playerCharacter->getSpriteSize().y)
				{
					_velocity.y = -SPEED;
				}
			}

			if (eventSystem->isPressed(Key::S))
			{
				if (_playerCharacter->getCurrentPosition().y < gfx->getCurrentWindowSize().h - _playerCharacter->getSpriteSize().y)
				{
					_velocity.y = SPEED;
				}
			}

			if (eventSystem->isPressed(Key::A)) {

				if (_playerCharacter->getCurrentPosition().x > 0)
				{
					_velocity.x = -SPEED;
				}
			}

			if (eventSystem->isPressed(Key::D))
			{
				if (_playerCharacter->getCurrentPosition().x < gfx->getCurrentWindowSize().w - _playerCharacter->getSpriteSize().x)
				{
					_velocity.x = SPEED;
				}
			}
		}

		if (eventSystem->isPressed(Mouse::BTN_LEFT))
		{
			if (SDL_GetTicks() >= _nextShotTime)
			{
				_nextShotTime = SDL_GetTicks() + _PC_FIRE_DELAY;
				fireAtEnemies();
			}
		}
	}
	else
	{
		if (!_isReplaying && eventSystem->isPressed(Key::SPACE))
		{
			_isReplaying = true;
		}
	}
}

void MyGame::update()
{
	if (_isReplaying)
	{
		for (auto& rock : _spaceRocks)
		{
			rock->isAlive = false;
			_numberOfAsteroids--;
		}

		deleteGameObjects();
		mySystem->destroyGameAI();

		createGameObjects();

		_isGameCompleted = false;
		_isReplaying = false;
	}

	if (!_isGameCompleted)
	{
		// Checking if the game has been won or lost 
		if (!_isGameCompleted && (_numberOfAsteroids == 0 || !_playerCharacter->getIsAlive()))
		{
			_isGameCompleted = true;
		}

		// Updating player character and the collsion box
		_playerCharacter->setCurrentPositionX(_playerCharacter->getCurrentPosition().x + _velocity.x);
		_playerCharacter->setCurrentPositionY(_playerCharacter->getCurrentPosition().y + _velocity.y);
		_colllisonBox.x = _playerCharacter->getCurrentPosition().x;
		_colllisonBox.y = _playerCharacter->getCurrentPosition().y;

		// Updating the reticle on the GUI
		_reticle->setCurrentPositionX(eventSystem->getMousePos().x - _reticle->getSpriteSize().x / 2);
		_reticle->setCurrentPositionY(eventSystem->getMousePos().y - _reticle->getSpriteSize().y / 1.5);

		// Collision detection between the player character and space rocks 
		for (auto& rock : _spaceRocks) {
			if (rock->isAlive && _colllisonBox.contains(rock->position))
			{
				if (sfx != nullptr)
				{
					MIX_Audio* collectionSound = ResourceManager::loadMP3("res/audio/794489__gobbe57__coin-pickup.wav");
					sfx->playSound(collectionSound);
				}

				rock->isAlive = false;
				_numberOfAsteroids--;
			}
		}

		// Collision detection between the player character and alien AI entities 
		detectPlayerAndEnemyCollision();
		mySystem->updateGameAI(Vector2f(_colllisonBox.x, _colllisonBox.y));

		_velocity.x = 0;
		_velocity.y = 0;
	}
}

void MyGame::render() 
{
	if (gfx == nullptr) return;

	// Rendering the background 
	renderBackground();

	// Rendering the space rocks 
	renderSpaceRocks("res/images/pixil-frame-051-27.png"); 

	// Rendering the AI entities
	mySystem->renderGameAI(gfx);

	// Rendering player character and the collison box
	if (_playerCharacter != nullptr && _playerCharacter->getIsAlive())
	{
		gfx->setDrawColor(SDL_COLOR_RED);
		gfx->drawRect(_colllisonBox);
		_playerCharacter->render(gfx);
	}

	// Rendering the reticle on the GUI
	if (_reticle != nullptr) _reticle->render(gfx);

}

void MyGame::renderUI() 
{
	if (gfx == nullptr) return;

	gfx->setDrawColor(SDL_COLOR_WHITE);
	std::string rocksRemainingStr = std::to_string(_numberOfAsteroids) + "/" + std::to_string(_maxNumberOfAsteriods);
	gfx->drawText("COLLECT THE SPACE ROCKS", 120, 25); 
	gfx->drawText(rocksRemainingStr, 500 - rocksRemainingStr.length() * 50, 60);

	if (_isGameCompleted)
	{
		if (_playerCharacter->getIsAlive())
		{
			gfx->drawText("YOU WON!", 300, 500);
		}
		else
		{
			gfx->drawText("YOU LOST!" , 300, 500);
		}

		gfx->drawText("PRESS SPACE TO REPLAY", 150, 550);

	}
}

void MyGame::deleteGameObjects()
{

	if (_playerCharacter != nullptr)
	{
		delete _playerCharacter;
		_playerCharacter = nullptr;
	}

	if (_reticle != nullptr)
	{
		delete _reticle;
		_reticle = nullptr;
	}
}

void MyGame::createGameObjects()
{
	// Space Rocks
	for (_numberOfAsteroids = 0; _numberOfAsteroids < _maxNumberOfAsteriods; _numberOfAsteroids++) {
		std::shared_ptr<SpaceRocks> spaceRock = std::make_shared<SpaceRocks>();
		spaceRock->isAlive = true;
		spaceRock->position = Point2(getRandom(200, 750), getRandom(150, 500));
		_spaceRocks.push_back(spaceRock);
	}

	// Player Character
	_playerCharacter = new (std::nothrow) Player(Vector2f({ 10.0f, 10.0f }), "res/images/red_ufo.png", gfx, Vector2i(64, 20));
	
	if (_playerCharacter != nullptr)
	{
		_colllisonBox.x = _playerCharacter->getCurrentPosition().x;
		_colllisonBox.y = _playerCharacter->getCurrentPosition().y;
	}

	// Reticle
	_reticle = new (std::nothrow) Reticle(Vector2f({ 30.0f, 30.0f }), "res/images/Reticle.png", gfx, Vector2i(32, 32));

	// AI Entities 
	std::vector<Vector2f> aiPosition1 = { Vector2f(200, 200), Vector2f(250, 100), Vector2f(300, 300), Vector2f(150, 500)};
	std::vector<Vector2f> aiPosition2 = { Vector2f(100, 400), Vector2f(300, 700), Vector2f(500, 900)};

	std::vector<Vector2f> aiWaypoints1 = { Vector2f(200, 150), Vector2f(600, 150), Vector2f(600, 400), Vector2f(200, 400) };
	std::vector<Vector2f> aiWaypoints2 = { Vector2f(300, 300), Vector2f(500, 500), Vector2f(700, 300), Vector2f(500, 100) };

	std::vector<std::string> aiTextures = { { "res/images/IDLE.png" },{"res/images/IDLE-1.png"}};
	mySystem->addTextures(aiTextures, gfx);

	mySystem->createGameAI(4, aiPosition1, Vector2f(_colllisonBox.x, _colllisonBox.y), aiWaypoints1, 0, Vector2i(32, 32), 2.0f);
	mySystem->createGameAI(3, aiPosition2, Vector2f(_colllisonBox.x, _colllisonBox.y), aiWaypoints2, 1, Vector2i(32, 32), 4.0f);
	 
	mySystem->displayGameAIInformation();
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

void MyGame::detectPlayerAndEnemyCollision()
{
	const SDL_FRect PLAYER_CHARACTER_RECT = {_playerCharacter->getCurrentPosition().x, _playerCharacter->getCurrentPosition().y, _playerCharacter->getSpriteSize().x, _playerCharacter->getSpriteSize().y};

	for (AI* aiEntity : mySystem->getAIEntities())
	{
		if (aiEntity != nullptr)
		{
			if (aiEntity->getIsAlive())
			{
				const SDL_FRect AI_RECT = { aiEntity->getCurrentPosition().x, aiEntity->getCurrentPosition().y, aiEntity->getSpriteSize().x, aiEntity->getSpriteSize().y };

				if (SDL_HasRectIntersectionFloat(&AI_RECT, &PLAYER_CHARACTER_RECT))
				{
					_playerCharacter->setHealth(_playerCharacter->getHealth() - 0.5f); 

					if (_playerCharacter->getHealth() <= 0.0f)
					{
						_playerCharacter->setIsAlive(false);
					}
				}
			}
		}
	}

}

void MyGame::fireAtEnemies()
{
	MIX_Audio* fireSound = ResourceManager::loadMP3("res/audio/878328__qvantor__8-bit-laser-shot.wav");
	sfx->playSound(fireSound);

	const SDL_FRect RETICLE_RECT = { _reticle->getCurrentPosition().x, _reticle->getCurrentPosition().y, _reticle->getSpriteSize().x, _reticle->getSpriteSize().y };

	for (AI* aiEntity : mySystem->getAIEntities())
	{
		if (aiEntity != nullptr)
		{
			if (aiEntity->getIsAlive())
			{
				const SDL_FRect AI_RECT = { aiEntity->getCurrentPosition().x, aiEntity->getCurrentPosition().y, aiEntity->getSpriteSize().x, aiEntity->getSpriteSize().y };

				if (SDL_HasRectIntersectionFloat(&AI_RECT, &RETICLE_RECT))
				{
					aiEntity->setCurrentHealth(aiEntity->getCurrentHealth() - 10.0f);

					if (aiEntity->getCurrentHealth() <= 0.0f)
					{
						aiEntity->setIsAlive(false);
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


