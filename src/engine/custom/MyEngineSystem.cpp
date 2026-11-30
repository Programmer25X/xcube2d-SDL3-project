#include "MyEngineSystem.h"


/* ==========================================
* // AI Methods 
* ========================================== */

AI::AI()
{
	_isAlive = true;
}

AI::AI(const Vector2f pPosition, const float pMovementSpeed, const AI_States& pState)
{
	_isAlive = true;
	_currentPosition = pPosition;
	_movementSpeed = std::abs(pMovementSpeed); // The absolute value prevents speed from being negative, as speed is a scalar quantity. 
	_currentState = pState; 
}

void AI::update()
{
	determineState(); // Decision Logic 
	manageStates(); // Finite-State Machine 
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
	if (!_isAlive) return; 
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

const Vector2f AI::getCurrentPosition() const { return _currentPosition; }

const Vector2f AI::getCurrentVelocity() const { return _currentVelocity;}

const float AI::getMovementSpeed() const { return _movementSpeed;}

const std::string AI::getCurrentState() const
{
	switch (_currentState)
	{
	case AI_States::Idle:
		return "IDLE";
	case AI_States::Patrol:
		return "PATROL";;
	case AI_States::Chase:
		return "CHASE";
	case AI_States::Flee:
		return "FLEE";
	default:
		return "NO VALID STATE";
	}

	return "NO VALID STATE";
}

const bool AI::getIsAlive() const { return _isAlive; }

void AI::setCurrentState(const AI_States& pState) { _currentState = pState; }

void AI::setCurrentPosition(const Vector2f& pPosition) { _currentPosition = pPosition;}

void AI::setVelocity(const Vector2f& pVelocity) { _currentVelocity = pVelocity; }

void AI::setMovementSpeed(const float pMovementSpeed) { _movementSpeed = std::abs(pMovementSpeed); } // The absolute value prevents speed from being negative, as speed is a scalar quantity. 

void AI::setIsAlive(const bool pIsAlive) { _isAlive = pIsAlive; }



/* ==========================================
* // My Engine System
* ========================================== */


void MyEngineSystem::createEntities(const unsigned int pNumberOfAI = 1, const std::vector<Vector2f>& pStartPositions = {})
{
	if (pNumberOfAI < 1)
	{
		printf("\ERROR:: NUMBER OF AI TO BE CREATED IS LESS THAN OR EQUAL TO 0\n");
		return;
	}
	else if (pNumberOfAI != std::size(pStartPositions))
	{
		printf("\ERROR:: NUMBER OF AI TO BE CREATED AND THE NUMBER OF POSITIONS PROVIDED ARE NOT EQUAL\n");
		return;
	}

	for (unsigned int i = 0; i < pNumberOfAI; i++)
	{
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i]);

		if (aiEntity != nullptr)
		{
			_aiEntities.push_back(aiEntity);
			printf("\nSUCCESS:: AI ENTITY CREATED\n");
		}
		else
		{
			printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY\n");
		}
	}
}

void MyEngineSystem::updateEntities()
{
	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			aiEntity->update();
		}
	}
}

void MyEngineSystem::getEntityInformation()
{
	for (unsigned int i = 0; i < std::size(_aiEntities); i++)
	{
		if (_aiEntities.at(i) != nullptr)
		{
			printf("\nAI ID: %d ", i+1);
			printf("\nAI ALIVE: %s", _aiEntities.at(i)->getIsAlive() ? "TRUE" : "FALSE\n"); 
			printf("\nAI POSITION: (X: %f, Y: %f", _aiEntities.at(i)->getCurrentPosition().x, _aiEntities.at(i)->getCurrentPosition().y);
			printf("\nAI VELOCITY: (X: %f, Y: %f", _aiEntities.at(i)->getCurrentVelocity().x, _aiEntities.at(i)->getCurrentVelocity().y);
			printf("\nAI MOVEMENT SPEED: %f", _aiEntities.at(i)->getMovementSpeed());
			printf("\nAI STATE: %s\n\n", (_aiEntities.at(i)->getCurrentState()).c_str()); 
		}
		else
		{
			printf("\WARNING:: AI ENTITY NULL\n");
		}
	}
}

void MyEngineSystem::destroyEntities()
{
	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			delete aiEntity;
			aiEntity = nullptr; 
			printf("\nSUCCESS:: AI ENTITY DELETED\n");

		}
		else
		{
			printf("\WARNING:: AI ENTITY NULL\n");

		}
	}
}
