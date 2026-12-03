#include "MyEngineSystem.h"


/* ==========================================
* // AI Methods 
* ========================================== */

AI::AI()
{
}

AI::AI(const Vector2f& pPosition, const Vector2f& pTarget, const float pMovementSpeed, const AI_States& pState)
{
	_isAlive = true;
	_currentHealth = _maxHealth;
	_currentPosition = pPosition;
	_targetPosition = pTarget; 
	_movementSpeed = std::abs(pMovementSpeed); // The absolute value prevents speed from being negative, as speed is a scalar quantity. 
	_currentState = pState;
}

AI::AI(const Vector2f& pPosition, const Vector2f& pTarget, const std::vector<Vector2f> pPatrolWaypoints, const float pMovementSpeed, const AI_States& pState)
{
	_isAlive = true;
	_currentHealth = _maxHealth;
	_currentPosition = pPosition;
	_targetPosition = pTarget;
	for (Vector2f waypoint : pPatrolWaypoints) { _waypoints.push(waypoint); }
	_movementSpeed = std::abs(pMovementSpeed); // The absolute value prevents speed from being negative, as speed is a scalar quantity. 
	_currentState = pState;
}

AI::AI(const Vector2f& pPosition, const Vector2f& pTarget, const std::vector<Vector2f> pPatrolWaypoints, const unsigned int pTextureID, const float pMovementSpeed, const AI_States& pState)
{
	_isAlive = true;
	_currentHealth = _maxHealth;
	_currentPosition = pPosition;
	_targetPosition = pTarget;
	for (Vector2f waypoint : pPatrolWaypoints) { _waypoints.push(waypoint); }
	_movementSpeed = std::abs(pMovementSpeed); // The absolute value prevents speed from being negative, as speed is a scalar quantity. 
	_currentState = pState;
	_textureID = pTextureID;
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
		case AI_States::Idle: break;
		case AI_States::Patrol: patrol(); break;
		case AI_States::Chase: chase(); break;
		case AI_States::Flee: flee(); break;
		default: break;
	}
}

void AI::determineState()
{
	if (!_isAlive) return; 

	if (calculateDistanceFromTarget() <= _proximityRange && _currentHealth > _maxHealth * 0.25f)
	{	_currentState = AI_States::Chase;
		return;
	}

	if (calculateDistanceFromTarget() <= _proximityRange && _currentHealth <= _maxHealth * 0.25f)
	{
		_currentState = AI_States::Flee;
		return;
	}

	if (_currentState == AI_States::Idle)
	{
		_currentState = AI_States::Patrol;
		return;
	}

	_currentState = AI_States::Idle; return;
}

void AI::patrol()
{
	if (!_waypoints.empty())
	{
		Vector2f tempWaypoint = _waypoints.front();

		if (_currentPosition.x < _waypoints.front().x) { _currentPosition.x += _movementSpeed; }
		if (_currentPosition.x > _waypoints.front().x) { _currentPosition.x -= _movementSpeed; }
		if (_currentPosition.y < _waypoints.front().y) { _currentPosition.y += _movementSpeed; }
		if (_currentPosition.y > _waypoints.front().y) { _currentPosition.y -= _movementSpeed; }
		
		if (_currentPosition.x == _waypoints.front().x && _currentPosition.y == _waypoints.front().y)
		{
			_waypoints.pop();
			_waypoints.push(tempWaypoint);
		}
	}
	else
	{
		printf("WARNING:: WAYPOINTS QUEUE IS EMPTY"); 
	}
}

const float AI::calculateDistanceFromTarget() const
{
	// Using Pythagoras
	float dx = _targetPosition.x - _currentPosition.x;
	float dy = _targetPosition.y - _currentPosition.y;
	float distance = SDL_sqrtf((dx * dx) + (dy * dy));
	return distance; 
}

void AI::chase()
{
	if (_currentPosition.x < _targetPosition.x) { _currentPosition.x += _movementSpeed; }
	if (_currentPosition.x > _targetPosition.x) { _currentPosition.x -= _movementSpeed; }
	if (_currentPosition.y < _targetPosition.y) { _currentPosition.y += _movementSpeed; }
	if (_currentPosition.y > _targetPosition.y) { _currentPosition.y -= _movementSpeed; }
}

void AI::flee()
{
	if (_currentPosition.x < _targetPosition.x) { _currentPosition.x -= _movementSpeed; }
	if (_currentPosition.x > _targetPosition.x) { _currentPosition.x += _movementSpeed; }
	if (_currentPosition.y < _targetPosition.y) { _currentPosition.y -= _movementSpeed; }
	if (_currentPosition.y > _targetPosition.y) { _currentPosition.y += _movementSpeed; }
}

// Getter and Setter Methods

const Vector2f AI::getCurrentPosition() const { return _currentPosition; }

const Vector2f AI::getCurrentVelocity() const { return _currentVelocity;}

const Vector2f AI::getTargetPosition() const { return _targetPosition; }

const float AI::getMovementSpeed() const { return _movementSpeed;}

const float AI::getProximityRange() const { return _proximityRange; }

const float AI::getCurrentHealth() const { return _currentHealth; }

const float AI::getMaxHealth() const { return _maxHealth; }

const bool AI::getIsAlive() const { return _isAlive; }

void AI::setCurrentState(const AI_States& pState) { _currentState = pState; }

void AI::setCurrentPosition(const Vector2f& pPosition) { _currentPosition = pPosition;}

void AI::setTarget(const Vector2f& pTargetPosition) { _targetPosition = pTargetPosition; }

void AI::setVelocity(const Vector2f& pVelocity) { _currentVelocity = pVelocity; }

void AI::setMovementSpeed(const float pMovementSpeed) { _movementSpeed = std::abs(pMovementSpeed); } // The absolute value prevents speed from being negative, as it is a scalar quantity. 

void AI::setProximityRange(const float pProximityRange) { _proximityRange = std::abs(pProximityRange); } // The absolute value prevents proximity range from being negative, as it is a scalar quantity.

void AI::setCurrentHealth(const float pCurrentHealth) { _currentHealth = pCurrentHealth; }

void AI::setMaxHealth(const float pMaxHealth) { _maxHealth = pMaxHealth; }

void AI::setIsAlive(const bool pIsAlive) { _isAlive = pIsAlive; }

void AI::setTextureID(const unsigned int pTextureID) { _textureID = pTextureID; }

const unsigned int AI::getTextureID() const { return _textureID; }

const std::string AI::getCurrentState() const
{
	switch (_currentState)
	{
	case AI_States::Idle: return "IDLE";
	case AI_States::Patrol: return "PATROL";;
	case AI_States::Chase: return "CHASE";
	case AI_States::Flee: return "FLEE";
	default: return "NO VALID STATE";
	}

	return "NO VALID STATE";
}


/* ==========================================
* // My Engine System
* ========================================== */

MyEngineSystem::MyEngineSystem()
{
}

MyEngineSystem::~MyEngineSystem()
{
	printf("DEBUG: MyEngineSystem::~MyEngineSystem() started\n");
	destroyGameAI(); 
	printf("DEBUG: MyEngineSystem::~MyEngineSystem() finished\n");
}

void MyEngineSystem::addTextures(std::map<unsigned int, std::string>& pTextures, std::shared_ptr<GraphicsEngine> pGFX)
{
	if (pGFX != nullptr)
	{
		for (unsigned int i = 0; i < std::size(pTextures); i++)
		{
			if (!pTextures.at(i).empty())
			{
				std::string& fileName = pTextures.at(i);
				SDL_Texture* textureToAdd = nullptr;
				SDL_Surface* textureSurface = IMG_Load(fileName.c_str());

				if (textureSurface != nullptr)
				{
					textureToAdd = pGFX->createTextureFromSurface(textureSurface);

					if (textureToAdd != nullptr)
					{
						_aiTextures.push_back(textureToAdd);
						_aiSurfaceFileNames.push_back(pTextures.at(i));
						printf("%s\n", _aiSurfaceFileNames.at(i).c_str()); 
					}
					else
					{
						printf("ERROR:: TEXTURE TO ADD NULL\n");
					}

				}
				else
				{
					printf("ERROR:: SURFACE NULL\n");
				}
			}
		}
	}
	else
	{
		printf("\ERROR:: GRAPHICS ENGINE NULL\n");
	}
}



/// <summary>
/// Creates the specified number of AI entities
/// </summary>
/// <param name="pNumberOfAI"</param> 
/// <param name="pStartPositions"></param>
void MyEngineSystem::createGameAI(const unsigned int pNumberOfAI = 1, const std::vector<Vector2f>& pStartPositions = {}, const Vector2f& pTarget = {})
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
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i], pTarget);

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

void MyEngineSystem::createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints)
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
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i], pTarget, pWaypoints);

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

void MyEngineSystem::createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints, const unsigned int pTextureID)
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
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i], pTarget, pWaypoints, pTextureID);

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

/// <summary>
/// Updates AI inside the game loop
/// </summary>
/// <param name="pGFX"></param>
void MyEngineSystem::updateGameAI(std::shared_ptr<GraphicsEngine> pGFX, Vector2f& pTargetPosition)
{
	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			aiEntity->setTarget(pTargetPosition);
			aiEntity->update();
		}
	}
}

/// <summary>
/// Prints the information of each AI
/// </summary>
void MyEngineSystem::getGameAIInformation()
{
	for (unsigned int i = 0; i < std::size(_aiEntities); i++)
	{
		if (_aiEntities.at(i) != nullptr)
		{
			printf("\nAI ID: %d ", i+1);
			printf("\nAI TEXTURE ID: %d", _aiEntities.at(i)->getTextureID());
			printf("\nAI ALIVE: %s", _aiEntities.at(i)->getIsAlive() ? "TRUE" : "FALSE\n"); 
			printf("\nAI HEALTH: %f", _aiEntities.at(i)->getCurrentHealth());
			printf("\nAI MAX HEALTH: %f", _aiEntities.at(i)->getMaxHealth()); 
			printf("\nAI POSITION: (X: %f, Y: %f)", _aiEntities.at(i)->getCurrentPosition().x, _aiEntities.at(i)->getCurrentPosition().y);
			printf("\nAI TARGET POSITION: (X: %f, Y: %f)", _aiEntities.at(i)->getTargetPosition().x, _aiEntities.at(i)->getTargetPosition().y); 
			printf("\nAI VELOCITY: (X: %f, Y: %f)", _aiEntities.at(i)->getCurrentVelocity().x, _aiEntities.at(i)->getCurrentVelocity().y);
			printf("\nAI MOVEMENT SPEED: %f", _aiEntities.at(i)->getMovementSpeed());
			printf("\nAI STATE: %s\n\n", (_aiEntities.at(i)->getCurrentState()).c_str()); 
		}
		else
		{
			printf("\WARNING:: AI ENTITY NULL\n");
		}
	}
}

void MyEngineSystem::destroyGameAI()
{
	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			delete aiEntity;
			aiEntity = nullptr; 
			//printf("SUCCESS:: AI ENTITY DELETED\n");
		}
		else
		{
			printf("\ERROR:: AI ENTITY NULL\n");
		}
	}
}

void MyEngineSystem::renderGameAI(std::shared_ptr<GraphicsEngine> pGFX)
{
	if (std::size(_aiTextures) > 0)
	{
		if (pGFX != nullptr)
		{
			for (AI* aiEntity : _aiEntities)
			{
				if (aiEntity != nullptr)
				{
					if (aiEntity->getIsAlive())
					{
						SDL_Rect* rect = new SDL_Rect({ (int)aiEntity->getCurrentPosition().x, (int)aiEntity->getCurrentPosition().y, (int)32.0f, (int)32.0f });
						SDL_Texture* textureToLoad = _aiTextures.at(aiEntity->getTextureID());
						pGFX->drawTexture(textureToLoad, rect, SDL_FLIP_NONE);
					}
				}
				else
				{
					printf("\WARNING:: AI ENTITY NULL\n");
				}
			}
		}
		else
		{
			printf("\ERROR:: GRAPHICS ENGINE NULL\n");
		}
	}
	else
	{
		printf("\ERROR:: NO TEXTURES CACHED\n");
	}

}

/// <summary>
/// Renders the AI -- This will be changed later for textures
/// </summary>
/// <param name="pGFX"></param>
/// 
/// 
/// 
/*
* void MyEngineSystem::renderGameAI(std::shared_ptr<GraphicsEngine> pGFX)
{
	if (pGFX != nullptr)
	{
		for (AI* aiEntity : _aiEntities)
		{
			if (aiEntity != nullptr)
			{
				if (aiEntity->getIsAlive())
				{
					SDL_Rect* rect = new SDL_Rect({ (int)aiEntity->getCurrentPosition().x, (int)aiEntity->getCurrentPosition().y, (int)32.0f, (int)32.0f });
					SDL_Color white = SDL_COLOR_AQUA;
					pGFX->drawRect(rect, white);
				}
			}
		}
	}
	else
	{
		printf("\ERROR:: GRAPHICS ENGINE NULL\n");
	}
}
*/


