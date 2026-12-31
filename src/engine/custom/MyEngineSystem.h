#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../GameMath.h"
#include "../GraphicsEngine.h"
#include "../EngineCommon.h"

#include <vector>
#include <queue>


/* ==========================================
* // AI Class 
* ========================================== */

enum class AI_States {Idle, Patrol, Chase, Flee};

class AI
{
private:
	// State
	AI_States _currentState = AI_States::Idle;

	// Position and Movement Data
	Vector2f _currentPosition = {};
	Vector2f _currentVelocity = {};
	Vector2f _targetPosition = {};
	std::queue<Vector2f> _waypoints = {}; 
	float _movementSpeed = 10.0f;
	float _proximityRange = 200.0f; 
	Vector2i _spriteSize = Vector2i(32, 32);

	// Health Data
	float _currentHealth = 0.0f;
	float _maxHealth = 100.0f; 
	bool _isAlive = false; 

	// Textures 
	unsigned int _textureID = 0;


public:
	AI(); // Default Constructor
	AI(const Vector2f& pPosition, const Vector2f& pTarget, const std::vector<Vector2f>& pPatrolWaypoints, const unsigned int pTextureID, const Vector2i& pSpriteSize = Vector2i(32, 32), const float pMovementSpeed = 2.0f,
		const AI_States& pState = AI_States::Idle); // Creating AI entities with waypoints 

	void update(); // Updates the AI entity's behaviour during runtime
	void manageStates(); // AI entity's finite-state machine (FSM)
	void determineState(); // Decision logic for the AI entity
	void chase(); // Chase behaviour
	void flee(); // Flee behaviour
	void patrol(); // Patrol behaviour

	const float calculateDistanceFromPlayer() const; // Calculates and gets distance from the AI entity's target

	const Vector2f getCurrentPosition() const; // Gets the AI entity's current x and y position
	const Vector2f getCurrentVelocity() const; // Gets the AI entity's current x and y velocity 
	const Vector2f getTargetPosition() const; // // Gets the AI entity's x and y target position
	const float getMovementSpeed() const; // Gets the AI entity's current movement speed
	const float getProximityRange() const;  // Gets the entity's AI proximity detecton range 
	const float getCurrentHealth() const; // Gets the AI entity's current health
	const float getMaxHealth() const; // Gets the AI entity's maximum health
	const bool getIsAlive() const; // Gets if the AI entity is alive
	const std::string getCurrentState() const; // Gets the AI entity's current state 
	const unsigned int getTextureID() const; // Gets the AI entity's textureID
	const Vector2i getSpriteSize() const; // Gets the AI entity's sprite size

	void setCurrentState(const AI_States& pState); // Sets the AI entity's current movement speed
	void setCurrentPosition(const Vector2f& pPosition); // Sets the AI entity's current x and y position
	void setTarget(const Vector2f& pTargetPosition); // Sets the AI entity's current x and y target position
	void setVelocity(const Vector2f& pVelocity); // Sets the AI entity's current x and y velocity
	void setMovementSpeed(const float pMovementSpeed);  // Sets the AI entity's current movement speed
	void setProximityRange(const float pProximityRange); // Sets the AI entity's proximity detection range
	void setCurrentHealth(const float pCurrentHealth);  // Sets the AI entity's current health
	void setMaxHealth(const float pMaxHealth);  // Sets the AI entity's maximum health
	void setIsAlive(const bool pIsAlive); // Sets if the AI entity us alive
	void setTextureID(const unsigned int pTextureID); // Sets the AI entity's textureID
	void setSpriteSize(const Vector2i& pSpriteSize); // Sets the AI entity's sprite size
};


/* ==========================================
* // My Engine System
* ========================================== */

class MyEngineSystem
{
	friend class XCube2Engine;

private:
	// AI entities
	std::vector<AI*> _aiEntities = {};

	// Cached textures
	std::vector<SDL_Texture*> _aiTextures = {};
	std::vector<std::string> _aiSurfaceFileNames = {};

	// Updating AI
	bool _updateGameAI = true; 


public:
	MyEngineSystem(); // Constructor
	~MyEngineSystem(); // Deconstructor

	const std::vector<AI*> getAIEntities();
	const std::vector<SDL_Texture*> getAITextures() const;
	const std::vector<std::string> getAISurfaceFileNames() const; 

	void addTextures(std::vector<std::string>& pTextures, const std::shared_ptr<GraphicsEngine> pGFX); // Creates textures from image files located in the build directory
	void displayCachedTexturesInformation(); // Displays the information for the cached textures in the console
	void destroyAITextures(); // Destroys the cachd AI textures to prevent memory leaks

	void createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints, const unsigned int pTextureID, const Vector2i& pSpriteSize = Vector2i(32, 32), const float pSpeed = 2.0f, const AI_States& pState = AI_States::Idle); // Creating AI entities with waypoints

	void updateGameAI(const Vector2f& pTargetPosition); // Updates each game AI entity during runtime
	void displayGameAIInformation(); // Displays the information of each game AI entity in the console
	void destroyGameAI(); // Destroys each game AI entity to prevent memory leaks
	void renderGameAI(const std::shared_ptr<GraphicsEngine> pGFX); // Renders each game AI entity on screen using the graphics system
	void renderAIHealthBars(const std::shared_ptr<GraphicsEngine> pGFX); // Renders each AI entity health bar on screen using the graphics system
};


#endif