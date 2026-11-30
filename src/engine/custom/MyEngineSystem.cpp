#include "MyEngineSystem.h"


/* ==========================================
* // AI Methods 
* ========================================== */

AI::AI()
{
}

AI::AI(const Vector2f pPosition, const float pMovementSpeed, const AI_States& pState)
{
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

const Vector2f AI::getCurrentVelocity() const { return _currentVelocity;}

const float AI::getMovementSpeed() const { return _movementSpeed;}

void AI::setCurrentState(const AI_States& pState) { _currentState = pState; }

void AI::setCurrentPosition(const Vector2f& pPosition) { _currentPosition = pPosition;}

void AI::setVelocity(const Vector2f& pVelocity) { _currentVelocity = pVelocity; }

void AI::setMovementSpeed(const float pMovementSpeed) { _movementSpeed = std::abs(pMovementSpeed); } // The absolute value prevents speed from being negative, as speed is a scalar quantity. 



/* ==========================================
* // My Engine System
* ========================================== */


void MyEngineSystem::createEntities(const unsigned int pNumberOfAI = 1, const std::vector<Vector2f>& pStartPositions = {})
{
	if (pNumberOfAI < 1)
	{
		printf("\nWARNING:: NUMBER OF AI TO BE CREATED IS LESS THAN OR EQUAL TO 0\n");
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
	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			//printf("/nEntity Number: " )
			printf("\nAI POSITION: (X: %f, Y: %f", aiEntity->getCurrentPosition().x, aiEntity->getCurrentPosition().y);
			printf("\nAI VELOCITY: (X: %f, Y: %f", aiEntity->getCurrentVelocity().x, aiEntity->getCurrentVelocity().y);
			printf("\nAI MOVEMENT SPEED: %f\n", aiEntity->getMovementSpeed());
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
