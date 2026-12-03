#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../GameMath.h"
#include "../GraphicsEngine.h"
#include "../EngineCommon.h"

#include <vector>
#include <queue>
#include <map>


/* ==========================================
* // AI Class 
* ========================================== */

enum class AI_States {Idle, Patrol, Chase, Flee};

class AI
{
	friend class XCube2Engine;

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

	// Health Data
	float _currentHealth = 0.0f;
	float _maxHealth = 100.0f; 
	bool _isAlive = false; 

	// Textures 
	unsigned int _textureID = 0;


public:
	AI(); // Default Constructor
	AI(const Vector2f& pPosition, const Vector2f& pTarget, const float pMovementSpeed = 2.0f, const AI_States& pState = AI_States::Idle); // Creating AI entities without waypoints 
	AI(const Vector2f& pPosition, const Vector2f& pTarget, const std::vector<Vector2f> pPatrolWaypoints, const float pMovementSpeed = 2.0f, const AI_States& pState = AI_States::Idle); // Creating AI entities with waypoints 
	AI(const Vector2f& pPosition, const Vector2f& pTarget, const std::vector<Vector2f> pPatrolWaypoints, const unsigned int pTextureID, const float pMovementSpeed = 2.0f, const AI_States& pState = AI_States::Idle); // Creating AI entities with waypoints 

	void update();
	void manageStates();
	void determineState();
	void chase();
	void flee();
	void patrol();

	const float calculateDistanceFromTarget() const; 

	const Vector2f getCurrentPosition() const;
	const Vector2f getCurrentVelocity() const;
	const Vector2f getTargetPosition() const;
	const float getMovementSpeed() const; 
	const float getProximityRange() const;
	const float getCurrentHealth() const;
	const float getMaxHealth() const;
	const bool getIsAlive() const; 
	const std::string getCurrentState() const;
	const unsigned int getTextureID() const;

	void setCurrentState(const AI_States& pState); 
	void setCurrentPosition(const Vector2f& pPosition);
	void setTarget(const Vector2f& pTargetPosition);
	void setVelocity(const Vector2f& pVelocity);
	void setMovementSpeed(const float pMovementSpeed); 
	void setProximityRange(const float pProximityRange);
	void setCurrentHealth(const float pCurrentHealth);
	void setMaxHealth(const float pMaxHealth);
	void setIsAlive(const bool pIsAlive); 
	void setTextureID(const unsigned int pTextureID); 
};


/* ==========================================
* // My Engine System
* ========================================== */

class MyEngineSystem
{
	friend class XCube2Engine;

private:
	std::vector<AI*> _aiEntities = {};
	std::vector<SDL_Texture*> _aiTextures = {};
	std::vector<std::string> _aiSurfaceFileNames = {};


public:

	MyEngineSystem(); 
	~MyEngineSystem(); 

	void addTextures(std::map<unsigned int, std::string>& pTextures, std::shared_ptr<GraphicsEngine> pGFX);

	void createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget); // Creating AI entities without waypoints 
	void createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints); // Creating AI entities with waypoints
	void createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints, const unsigned int pTextureID); // Creating AI entities with waypoints


	void updateGameAI(std::shared_ptr<GraphicsEngine> pGFX, Vector2f& pTargetPosition);
	void getGameAIInformation();
	void destroyGameAI();
	void renderGameAI(std::shared_ptr<GraphicsEngine> pGFX);
};


#endif