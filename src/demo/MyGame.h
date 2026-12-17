#ifndef __TEST_GAME_H__
#define __TEST_GAME_H__

#include "../engine/AbstractGame.h"

#include <map> 

struct GameKey {
	Point2 pos;
	bool isAlive;
};

class MyGame : public AbstractGame {
	private:
		Rect box;
		Vector2i velocity;
		std::vector<std::shared_ptr<GameKey>> gameKeys;

		/* GAMEPLAY */
		int score, numKeys, lives;
		bool gameWon; 
		std::vector<Vector2f> _damageObjects;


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

class Player
{

private:
	Vector2f _currentPosition = {};
	SDL_Texture* _texture = nullptr;

public:
	Player();
	Player(Vector2f& pStartPosition, std::string& pfilePath); 
	~Player(); 
};

#endif