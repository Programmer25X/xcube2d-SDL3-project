#ifndef __TEST_GAME_H__
#define __TEST_GAME_H__

#include "../engine/AbstractGame.h"

struct SpaceRocks {
	Point2 position;
	bool isAlive;
	unsigned int width = 16;
	unsigned int height = 16;
};

// ======================================================================================= //
// ======================== GameObject Class for the GAME DEMO =========================== //
// ======================================================================================= //

class GameObject
{
protected:
	Vector2f _currentPosition = {};
	Vector2i _spriteSize = {};
	SDL_Texture* _texture = nullptr;
	bool _isRendering = true;

public:
	const Vector2f getCurrentPosition() const;
	const Vector2i getSpriteSize() const;

	void setCurrentPositionX(const float pX);
	void setCurrentPositionY(const float pY);

	void createTexture(const std::string& pFilePath, const std::shared_ptr<GFX> pGFX);
	void render(const std::shared_ptr<GFX> pGFX);
};

// ======================================================================================= //
// ======================== Reticle Class for the GAME DEMO ============================== //
// ======================================================================================= //

class Reticle : public GameObject
{
public:
	Reticle(const Vector2f& pStartPosition, const std::string& pfilePath, const std::shared_ptr<GFX> pGFX, const Vector2i& pSpriteSize);
	~Reticle(); 
};

// ======================================================================================= //
// ======================== Player Class for the GAME DEMO =============================== //
// ======================================================================================= //

class Player : public GameObject
{
private:
	bool _isAlive = true;
	float _health = 100.0f;
	float _maxHealth = 100.0f; 

public:
	Player(const Vector2f& pStartPosition, const std::string& pfilePath, const std::shared_ptr<GFX> pGFX, const Vector2i& pSpriteSize = { 32, 32 });
	~Player();


	const float getHealth() const; 
	const float getIsAlive() const;


	void setHealth(const float pAmount); 
	void setIsAlive(const bool pIsAlive); 

	void render(const std::shared_ptr<GFX> PGFX); 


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
		int _maxNumberOfAsteriods, _numberOfAsteroids;
		bool _isGameCompleted = false; 
		bool _isReplaying = true; 
		unsigned int _nextShotTime = 0; 
		const unsigned int _PC_FIRE_DELAY = 200;

		std::vector<Vector2f> _damageObjects;
		Player* _playerCharacter = nullptr;
		Reticle* _reticle = nullptr; 

		void deleteGameObjects(); 
		void createGameObjects(); 
		void renderBackground(); 

		void handleKeyEvents();
		void update();
		void render();
		void renderUI();

		void detectPlayerAndEnemyCollision();
		void fireAtEnemies();
		void renderSpaceRocks(const std::string& filePath); 


	public:
        MyGame();
		~MyGame();

};
#endif