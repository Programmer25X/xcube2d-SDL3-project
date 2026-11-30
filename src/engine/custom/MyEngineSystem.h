#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../GameMath.h"
#include "../EngineCommon.h"

#include <vector>
#include <cmath>


/* ==========================================
* // AI Class 
* ========================================== */

enum class AI_States {Idle, Patrol, Chase, Flee};

class AI
{
	friend class XCube2Engine;

private:
	AI_States _currentState = AI_States::Idle;
	Vector2f _currentPosition = {};
	Vector2f _currentVelocity = {};
	float _movementSpeed = 10.0f;
	bool _isAlive = false; 

public:
	AI(); // Default Constructor
	AI(const Vector2f pPosition, const float pMovementSpeed = 10.0f, const AI_States& pState = AI_States::Idle);

	void update();
	void manageStates();
	void determineState();
	void chase(const Vector2f& pTargetPosition);
	void flee(const Vector2f& pFleePosition);
	void patrol();

	const Vector2f getCurrentPosition() const;
	const Vector2f getCurrentVelocity() const;
	const float getMovementSpeed() const; 
	const std::string getCurrentState() const;
	const bool getIsAlive() const; 

	void setCurrentState(const AI_States& pState); 
	void setCurrentPosition(const Vector2f& pPosition);
	void setVelocity(const Vector2f& pVelocity);
	void setMovementSpeed(const float pMovementSpeed); 
	void setIsAlive(const bool pIsAlive); 
};


/* ==========================================
* // My Engine System
* ========================================== */

class MyEngineSystem
{
	friend class XCube2Engine;

private:
	std::vector<AI*> _aiEntities = {};

public:
	void createEntities(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions);
	void updateEntities();
	void getEntityInformation(); 
	void destroyEntities();
};


#endif