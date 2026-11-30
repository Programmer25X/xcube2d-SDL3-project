#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../GameMath.h"
#include "../EngineCommon.h"

#include <vector>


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
	Vector2f _velocity = {};
	float _movementSpeed = 10.0f;

public:
	AI(); 

	void update();
	void manageStates();
	void determineState();
	void chase(const Vector2f& pTargetPosition);
	void flee(const Vector2f& pFleePosition);
	void patrol();

	const std::string getCurrentState() const;
	const Vector2f getCurrentPosition() const;
	const Vector2f getVelocity() const;
	const float getMovementSpeed() const; 

	void setState(const AI_States& pState); 
};


/* ==========================================
* // My Engine System
* ========================================== */

class MyEngineSystem
{
	friend class XCube2Engine;

private:
	std::vector<AI*> _aiEntities;

public:
};


#endif