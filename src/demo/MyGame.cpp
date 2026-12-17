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

void Player::setCurrentPositionX(const float pX) { _currentPosition.x += pX; }

void Player::setCurrentPositionY(const float pY) { _currentPosition.y += pY; }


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

MyGame::MyGame() : AbstractGame(), score(0), lives(3), numKeys(5), gameWon(false), _collisonBox(5, 5, 32, 16) {
	TTF_Font* font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
	gfx->useFont(font);
	gfx->setVerticalSync(true);

	for (int i = 0; i < numKeys; i++) {
		std::shared_ptr<GameKey> k = std::make_shared<GameKey>();
		k->isAlive = true;
		k->pos = Point2(getRandom(0, 750), getRandom(0, 550));
		gameKeys.push_back(k);
	}

	_playerCharacter = new (std::nothrow) Player(Vector2f({ 10.0f, 10.0f }), "res/images/purple_ufo.png", gfx, Vector2i(32, 10));

	std::vector<Vector2f> aiPosition1 = { Vector2f(200, 50), Vector2f(700, 100)};
	std::vector<Vector2f> aiPosition2 = { Vector2f(100, 50) };

	std::vector<Vector2f> aiWaypoints1 = { Vector2f(500, 50), Vector2f(500, 300), Vector2f(400, 300), Vector2f(400, 50) };
	std::vector<Vector2f> aiWaypoints2 = { Vector2f(600, 100), Vector2f(600, 500), Vector2f(300, 500), Vector2f(300, 100)};

	std::vector<std::string> aiTextures = { { "res/images/red_ufo.png" },{"res/images/purple_ufo.png"}};

	mySystem->addTextures(aiTextures, gfx);

	mySystem->createGameAI(2, aiPosition1, Vector2f(_collisonBox.x, _collisonBox.y), aiWaypoints1, 0, Vector2i(32, 10));
	mySystem->createGameAI(1, aiPosition2, Vector2f(_collisonBox.x, _collisonBox.y), aiWaypoints2, 1, Vector2i(32, 10));

	mySystem->displayGameAIInformation(); 
}

MyGame::~MyGame() 
{
	if (_playerCharacter != nullptr)
	{
		delete _playerCharacter;
		_playerCharacter = nullptr; 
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
		 backgroundTexture= gfx->createTextureFromSurface(textureSurface); // Creates the new texture to be cached b using the created surface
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

void MyGame::handleKeyEvents() {
	int speed = 3;

	if (eventSystem->isPressed(Key::W)) {
		velocity.y = -speed;
	}

	if (eventSystem->isPressed(Key::S)) {
		velocity.y = speed;
	}

	if (eventSystem->isPressed(Key::A)) {
		velocity.x = -speed;
	}

	if (eventSystem->isPressed(Key::D)) {
		velocity.x = speed;
	}
}

void MyGame::update() 
{
	_playerCharacter->setCurrentPositionX(velocity.x);
	_playerCharacter->setCurrentPositionY(velocity.y);

	_collisonBox.x = _playerCharacter->getCurrentPosition().x;
	_collisonBox.y = _playerCharacter->getCurrentPosition().y;



	for (auto key : gameKeys) {
		if (key->isAlive && _collisonBox.contains(key->pos)) {
			score += 200;
			key->isAlive = false;
			numKeys--;
		}
	}

	velocity.x = 0;
    velocity.y = 0;

	if (numKeys == 0) {
		gameWon = true;
	}

	_damageObjects = { Vector2f(_collisonBox.x, _collisonBox.y) };
	mySystem->updateGameAI(Vector2f(_collisonBox.x, _collisonBox.y));
	detectGameAIDamageCollisons(_damageObjects);



}

void MyGame::render() {

	renderBackground();

	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawRect(_collisonBox);

	gfx->setDrawColor(SDL_COLOR_YELLOW);
	for (auto key : gameKeys)
        if (key->isAlive)
		    gfx->drawCircle(key->pos, 5);

	mySystem->renderGameAI(gfx);
	if(_playerCharacter != nullptr) _playerCharacter->render(gfx); 

}

void MyGame::renderUI() {
	gfx->setDrawColor(SDL_COLOR_AQUA);
	std::string scoreStr = std::to_string(score);
	gfx->drawText(scoreStr, 780 - scoreStr.length() * 50, 25);

	if (gameWon)
		gfx->drawText("YOU WON", 250, 500);
}



void MyGame::detectGameAIDamageCollisons(std::vector<Vector2f>& pDamageObjectPositions)
{
	if (pDamageObjectPositions.empty())
	{
		printf("\nWARNING:: VECTOR OF DAMAGE OBJECTS IS EMPTY\n");
		return;
	}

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
			}
		}
	}

}


