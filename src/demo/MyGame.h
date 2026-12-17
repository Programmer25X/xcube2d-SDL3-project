#ifndef __TEST_GAME_H__
#define __TEST_GAME_H__

#include "../engine/AbstractGame.h"

struct SpaceRocks {
	Point2 position;
	bool isAlive;
	unsigned int width = 16;
	unsigned int height = 16;
};


class Projectile
{

};

// ======================================================================================= //
// ======================== Player Class for the GAME DEMO =============================== //
// ======================================================================================= //

class Player
{
private:
	Vector2f _currentPosition = {};
	Vector2i _spriteSize = {};
	SDL_Texture* _texture = nullptr;
	bool _isRendering = true;
	bool _isAlive = true;
	float _health = 100.0f; 

public:
	Player();
	Player(const Vector2f& pStartPosition, const std::string& pfilePath, const std::shared_ptr<GFX> pGFX, const Vector2i& pSpriteSize = { 32, 32 });
	~Player();

	const Vector2f getCurrentPosition() const;
	const Vector2i getSpriteSize() const;
	const float getHealth() const; 
	const float getIsAlive() const;

	void setCurrentPositionX(const float pX);
	void setCurrentPositionY(const float pY);
	void setHealth(const float pAmount); 
	void setIsAlive(const bool pIsAlive); 

	void createTexture(const std::string& pFilePath, const std::shared_ptr<GFX> pGFX);
	void render(const std::shared_ptr<GFX> pGFX);
};


// ======================================================================================= //
// ======================== MyGame Class for the GAME DEMO =============================== //
// ======================================================================================= //

class MyGame : public AbstractGame {
	private:
		Rect _colllisonBox;
		Vector2i _velocity;
		std::vector<std::shared_ptr<SpaceRocks>> _spaceRocks;

		/* GAMEPLAY */
		int _score, _numberOfAsteroids, lives;
		bool _isGameCompleted = false; 

		std::vector<Vector2f> _damageObjects;
		Player* _playerCharacter = nullptr;


		void createGameObjects(); 
		void renderBackground(); 

		void handleKeyEvents();
		void update();
		void render();
		void renderUI();

		void detectGameAIDamageCollisons(std::vector<Vector2f>& pDamageObjectPositions);
		void renderSpaceRocks(const std::string& filePath); 


	public:
        MyGame();
		~MyGame();

};
#endif