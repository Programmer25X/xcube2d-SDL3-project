#include "MyEngineSystem.h"
#include "../GameMath.h"

#include <vector>

/* ==========================================
* // AI Methods 
* ========================================== */

void AI::update()
{
}

void AI::manageStates()
{
	switch (_currentState)
	{
	case AI_States::Idle:
		std::cout << "AI Idle\n";
		break;
	case AI_States::Patrol:
		std::cout << "AI Patrolling\n";
		break;
	case AI_States::Chase:
		std::cout << "AI Chasing\n";
		//chase()
		break;
	case AI_States::Flee:
		std::cout << "AI Fleeing\n";
		//flee();
		break;
	default:
		break;
	}
}

void AI::determineState()
{
}

void AI::patrol()
{

}

void AI::chase(const Vector2f& pTargetPosition)
{
	if (_currentPosition.x < pTargetPosition.x) { _currentPosition.x += 1; }
	if (_currentPosition.x > pTargetPosition.x) { _currentPosition.x -= 1; }
	if (_currentPosition.y < pTargetPosition.y) { _currentPosition.y += 1; }
	if (_currentPosition.y > pTargetPosition.y) { _currentPosition.y -= 1; }
}

void AI::flee(const Vector2f& pFleePosition)
{
	if (_currentPosition.x < pFleePosition.x) { _currentPosition.x -= 1; }
	if (_currentPosition.x > pFleePosition.x) { _currentPosition.x += 1; }
	if (_currentPosition.y < pFleePosition.y) { _currentPosition.y -= 1; }
	if (_currentPosition.y > pFleePosition.y) { _currentPosition.y += 1; }
}

// Getter and Setter Methods

const std::string AI::getCurrentState() const { return std::string(); }

const Vector2f AI::getCurrentPosition() const { return _currentPosition; }

const Vector2f AI::getVelocity() const { return _velocity;}

const float AI::getMovementSpeed() const { return _movementSpeed;}

void AI::setState(const AI_States& pState) { _currentState = pState; }



/* ==========================================
* // 
* ========================================== */

