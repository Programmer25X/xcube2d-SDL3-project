#ifndef __TEST_GAME_H__
#define __TEST_GAME_H__

#include "../engine/AbstractGame.h"

struct GameKey {
	Point2 pos;
	bool isAlive;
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

public:
	Player();
	Player(const Vector2f& pStartPosition, const std::string& pfilePath, const std::shared_ptr<GFX> pGFX, const Vector2i& pSpriteSize = { 32, 32 });
	~Player();

	const Vector2f getCurrentPosition() const;

	void setCurrentPositionX(const float pX);
	void setCurrentPositionY(const float pY);

	void createTexture(const std::string& pFilePath, const std::shared_ptr<GFX> pGFX);
	void render(const std::shared_ptr<GFX> pGFX);
};


// ======================================================================================= //
// ======================== MyGame Class for the GAME DEMO =============================== //
// ======================================================================================= //

class MyGame : public AbstractGame {
	private:
		Rect _collisonBox;
		Vector2i velocity;
		std::vector<std::shared_ptr<GameKey>> gameKeys;

		/* GAMEPLAY */
		int score, numKeys, lives;
		bool gameWon; 
		std::vector<Vector2f> _damageObjects;
		Player* _playerCharacter = nullptr;



		void start(); 
		void renderBackground(); 

		void handleKeyEvents();
		void update();
		void render();
		void renderUI();

	public:
        MyGame();
		~MyGame();

	void detectGameAIDamageCollisons(std::vector<Vector2f>& pDamageObjectPositions); 
};
#endif