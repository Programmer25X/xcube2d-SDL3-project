#include "MyGame.h"


MyGame::MyGame() : AbstractGame(), score(0), lives(3), numKeys(5), gameWon(false), box(5, 5, 30, 30) {
	TTF_Font* font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
	gfx->useFont(font);
	gfx->setVerticalSync(true);

	for (int i = 0; i < numKeys; i++) {
		std::shared_ptr<GameKey> k = std::make_shared<GameKey>();
		k->isAlive = true;
		k->pos = Point2(getRandom(0, 750), getRandom(0, 550));
		gameKeys.push_back(k);
	}

	std::vector<Vector2f> aiPosition1 = { Vector2f(200, 50), Vector2f(700, 100)};
	std::vector<Vector2f> aiPosition2 = { Vector2f(100, 50) };

	std::vector<Vector2f> aiWaypoints1 = { Vector2f(500, 50), Vector2f(500, 300), Vector2f(400, 300), Vector2f(400, 50) };
	std::vector<Vector2f> aiWaypoints2 = { Vector2f(600, 100), Vector2f(600, 500), Vector2f(300, 500), Vector2f(300, 100)};

	std::vector<std::string> aiTextures = { { "res/images/Smile.png" },{ "res/images/Smile-Red.png" } };

	mySystem->addTextures(aiTextures, gfx);

	mySystem->createGameAI(2, aiPosition1, Vector2f(box.x, box.y), aiWaypoints1, 0, Vector2i(32, 32));
	mySystem->createGameAI(1, aiPosition2, Vector2f(box.x, box.y), aiWaypoints2, 0);

	mySystem->displayGameAIInformation(); 
}

MyGame::~MyGame() {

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

void MyGame::update() {
	box.x += velocity.x;
	box.y += velocity.y;

	for (auto key : gameKeys) {
		if (key->isAlive && box.contains(key->pos)) {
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

	_damageObjects = { Vector2f(box.x, box.y) };
	mySystem->updateGameAI(Vector2f(box.x, box.y));
	detectGameAIDamageCollisons(_damageObjects);

}

void MyGame::render() {

	renderBackground();

	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawRect(box);

	gfx->setDrawColor(SDL_COLOR_YELLOW);
	for (auto key : gameKeys)
        if (key->isAlive)
		    gfx->drawCircle(key->pos, 5);

	mySystem->renderGameAI(gfx);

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

Player::Player()
{
}

Player::Player(Vector2f& pStartPosition, std::string& pfilePath)
{
}

Player::~Player()
{
	if (_texture != nullptr)
	{
		SDL_DestroyTexture(_texture);
		_texture = nullptr; 
	}
}
