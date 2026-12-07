#include "MyEngineSystem.h"


/* ==========================================
* // AI Methods 
* ========================================== 
*/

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
	if (!_waypoints.empty()) // Checks if there are waypoints in the queue 
	{
		Vector2f tempWaypoint = _waypoints.front(); // Stores the waypoint to be pushed to the back of the queue (circular queue)

		if (_currentPosition.x < _waypoints.front().x) { _currentPosition.x += _movementSpeed; } // Move right
		if (_currentPosition.x > _waypoints.front().x) { _currentPosition.x -= _movementSpeed; } // Move left
		if (_currentPosition.y < _waypoints.front().y) { _currentPosition.y += _movementSpeed; } // Move down
		if (_currentPosition.y > _waypoints.front().y) { _currentPosition.y -= _movementSpeed; } // Move up
		
		if (_currentPosition.x == _waypoints.front().x && _currentPosition.y == _waypoints.front().y) // Checks of game AI entity has reached the target waypoint
		{
			_waypoints.pop(); // Removes the reached waypoint from the front of the queue
			_waypoints.push(tempWaypoint); // Adds the reached waypoint to the back of the queue
		}
	}
	else
	{
		printf("WARNING:: WAYPOINTS QUEUE IS EMPTY\n"); 
	}
}

const float AI::calculateDistanceFromTarget() const
{
	// Using Pythagoras to calculate the distance between game AI entity and target
	float dx = _targetPosition.x - _currentPosition.x;
	float dy = _targetPosition.y - _currentPosition.y;
	float distance = SDL_sqrtf((dx * dx) + (dy * dy));
	return distance; 
}

void AI::chase()
{
	if (_currentPosition.x < _targetPosition.x) { _currentPosition.x += _movementSpeed; } // Move right
	if (_currentPosition.x > _targetPosition.x) { _currentPosition.x -= _movementSpeed; } // Move left
	if (_currentPosition.y < _targetPosition.y) { _currentPosition.y += _movementSpeed; } // Move down
	if (_currentPosition.y > _targetPosition.y) { _currentPosition.y -= _movementSpeed; } // Move up
}

void AI::flee()
{
	if (_currentPosition.x < _targetPosition.x) { _currentPosition.x -= _movementSpeed; } // Move left
	if (_currentPosition.x > _targetPosition.x) { _currentPosition.x += _movementSpeed; } // Move right
	if (_currentPosition.y < _targetPosition.y) { _currentPosition.y -= _movementSpeed; } // Move up
	if (_currentPosition.y > _targetPosition.y) { _currentPosition.y += _movementSpeed; } // Move down
}


// Getter methods

const Vector2f AI::getCurrentPosition() const { return _currentPosition; } // Gets the AI entity's current x and y position 

const Vector2f AI::getCurrentVelocity() const { return _currentVelocity;} // Gets the AI entity's current x and y velocity 

const Vector2f AI::getTargetPosition() const { return _targetPosition; } // Gets the AI entity's x and y target position 

const float AI::getMovementSpeed() const { return _movementSpeed;} // Gets the AI entity's current movement speed

const float AI::getProximityRange() const { return _proximityRange; } // Gets the entity's AI proximity detecton range 

const float AI::getCurrentHealth() const { return _currentHealth; } // Gets the AI entity's current health

const float AI::getMaxHealth() const { return _maxHealth; } // Gets the AI entity's maximum health

const bool AI::getIsAlive() const { return _isAlive; } // Gets if the AI entity is alive

const unsigned int AI::getTextureID() const { return _textureID; } // Gets the AI entity's textureID

const std::string AI::getCurrentState() const // Gets the AI entity's current state 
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


// Setter methods

void AI::setCurrentState(const AI_States& pState) { _currentState = pState; } // Sets the AI entity's current movement speed

void AI::setCurrentPosition(const Vector2f& pPosition) { _currentPosition = pPosition;} // Sets the AI entity's current x and y position

void AI::setTarget(const Vector2f& pTargetPosition) { _targetPosition = pTargetPosition; } // Sets the AI entity's current x and y target position 

void AI::setVelocity(const Vector2f& pVelocity) { _currentVelocity = pVelocity; } // Sets the AI entity's current x and y velocity

void AI::setMovementSpeed(const float pMovementSpeed) { _movementSpeed = std::abs(pMovementSpeed); } // Sets the AI entity's current movement speed - the absolute value prevents speed from being negative, as it is a scalar quantity 

void AI::setProximityRange(const float pProximityRange) { _proximityRange = std::abs(pProximityRange); } // Sets the AI entity's proximity detection range - the absolute value prevents proximity range from being negative, as it is a scalar quantity.

void AI::setCurrentHealth(const float pCurrentHealth) { _currentHealth = pCurrentHealth; } // // Sets the AI entity's current health

void AI::setMaxHealth(const float pMaxHealth) { _maxHealth = pMaxHealth; } // Sets the AI entity's maximum health

void AI::setIsAlive(const bool pIsAlive) { _isAlive = pIsAlive; } // Sets if the AI entity us alive

void AI::setTextureID(const unsigned int pTextureID) { _textureID = pTextureID; } // Sets the AI entity's textureID



/* ==========================================
* // My Engine System
* ========================================== 
*/

MyEngineSystem::MyEngineSystem()
{
	printf("DEBUG: MyEngineSystem::MyEngineSystem() started\n");
}

MyEngineSystem::~MyEngineSystem()
{
	printf("DEBUG: MyEngineSystem::~MyEngineSystem() started\n");
	destroyGameAI(); 
	destroyAITextures();
	printf("DEBUG: MyEngineSystem::~MyEngineSystem() finished\n");
}

void MyEngineSystem::addTextures(std::vector<std::string>& pTextures, std::shared_ptr<GraphicsEngine> pGFX)
{
	if (pGFX != nullptr) // Checks if the graphics system esists 
	{
		for (unsigned int i = 0; i < std::size(pTextures); i++)
		{
			bool addTexture = true;

			if (!pTextures.at(i).empty()) // Checks the current texture to be cached exists
			{
				for (const std::string& filepath : _aiSurfaceFileNames)
				{
					if (filepath == pTextures.at(i)) // Checks if the texture to be cached has already been cached 
					{
						printf("\nWARNING:: TEXTURE WITH FILE PATH \"%s\" ALREADY CACHED", filepath.c_str());
						addTexture = false;
					}
				}

				if (addTexture) // If the texture has not been cached previously
				{
					std::string& fileName = pTextures.at(i); // A reference to the file path for the texture that is to be cached 
					SDL_Texture* textureToAdd = nullptr;
					SDL_Surface* textureSurface = IMG_Load(fileName.c_str()); // Creates the surface by loading the specified image file

					if (textureSurface != nullptr) // Checks if the created surface is null
					{
						textureToAdd = pGFX->createTextureFromSurface(textureSurface); // Creates the new texture to be cached bu using the created surface
						SDL_DestroySurface(textureSurface); // Destroys the SDL_Surface used to create the texture
						textureSurface = nullptr; 

						if (textureToAdd != nullptr) // Checks if the created texture is null
						{
							_aiTextures.push_back(textureToAdd); // Adds the new texture to the vector in which all the cached textures are stored
							_aiSurfaceFileNames.push_back(pTextures.at(i)); // Adds the filepath to a vector containing all used filepaths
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
	}
	else
	{
		printf("\ERROR:: GRAPHICS ENGINE NULL\n");
	}
}

void MyEngineSystem::displayCachedTextures()
{
	if (_aiSurfaceFileNames.empty()) // Checks if no game AI texture files are listed
	{
		printf("\ERROR:: CACHED GAME AI TEXTURES CANNOT BE LISTED AS THE VECTOR OF TEXTURES EMPTY\n");
		return;
	}
	
	// Displaying cached texture information
	printf("\n\nCACHED AI TEXTURES:");
	for (unsigned int i = 0; i < std::size(_aiSurfaceFileNames); i++)
	{
		printf("\nTEXTURE ID: %d\tTEXTURE FILE: %s", i, _aiSurfaceFileNames.at(i).c_str());
	}

	printf("\n"); 
}

void MyEngineSystem::destroyAITextures()
{
	if (_aiTextures.empty()) // Checks if no game AI texture files are listed
	{
		printf("\ERROR:: GAME AI TEXTURES CANNOT BE DELETED AS THE VECTOR OF TEXTURES EMPTY\n");
		return; 
	}

	for (SDL_Texture* aiTexture : _aiTextures)
	{
		if (aiTexture != nullptr)  // Checks if the game AI texture is null
		{
			SDL_DestroyTexture(aiTexture);
			aiTexture = nullptr;
		}
		else
		{
			printf("ERROR:: AI TEXTURE NULL\n");
		}
	}

	if (_aiSurfaceFileNames.empty()) // Checks if no game AI textures exists 
	{
		printf("\ERROR:: GAME AI TEXTURES CANNOT BE LISTED AS THE VECTOR OF TEXTURES EMPTY\n");
		return; 
	}

	for (std::string& filepath : _aiSurfaceFileNames)
	{
		_aiSurfaceFileNames.pop_back(); // Removes the file name from the list of texture file names 
	}

	printf("\nSUCCESS:: AI TEXTURES DELETED"); 
}

/// <summary>
/// Creates the specified number of AI entities
/// </summary>
/// <param name="pNumberOfAI"</param> 
/// <param name="pStartPositions"></param>
void MyEngineSystem::createGameAI(const unsigned int pNumberOfAI = 1, const std::vector<Vector2f>& pStartPositions = {}, const Vector2f& pTarget = {})
{
	if (pNumberOfAI < 1) // Checks if a valid number of game AI are to be created
	{
		printf("\ERROR:: NUMBER OF AI TO BE CREATED IS LESS THAN OR EQUAL TO 0");
		printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY\n");
		return;
	}
	else if (pNumberOfAI != std::size(pStartPositions)) // Checks if each game AI has a set start position 
	{
		printf("\ERROR:: NUMBER OF AI TO BE CREATED AND THE NUMBER OF POSITIONS PROVIDED ARE NOT EQUAL");
		printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY\n");
		return;
	}

	for (unsigned int i = 0; i < pNumberOfAI; i++)
	{
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i], pTarget);  // Creates new game AI entity 

		if (aiEntity != nullptr) // Checks if the new Game AI entity is null
		{
			_aiEntities.push_back(aiEntity); // Adds the new game AI to the vector of existing game AIs
			printf("\nSUCCESS:: AI ENTITY CREATED");
		}
		else
		{
			printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY\n");
		}
	}
}


void MyEngineSystem::createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints, const unsigned int pTextureID)
{
	if (pNumberOfAI < 1) // Checks if a valid number of game AI are to be created
	{
		printf("\nERROR:: NUMBER OF AI TO BE CREATED IS LESS THAN OR EQUAL TO 0");
		printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY\n");
		return;
	}
	
	if (pNumberOfAI != std::size(pStartPositions)) // Checks if each game AI has a set start position 
	{
		printf("\nERROR:: NUMBER OF AI TO BE CREATED AND THE NUMBER OF POSITIONS PROVIDED ARE NOT EQUAL");
		printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY\n");
		return;
	}
	
	if (pTextureID >= std::size(_aiTextures)) // Checks the textureID has been assigned a texture 
	{
		printf("\nERROR:: NO TEXTURE HAS BEEN ASSIGNED FOR THE PROVIDED TEXTURE ID: %d", pTextureID);
		printf("\nERROR:: AI ENTITY CREATED UNSUCCESSFULLY");
		displayCachedTextures(); // Displays cached texture information to the user
		return;
	}

	for (unsigned int i = 0; i < pNumberOfAI; i++)
	{
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i], pTarget, pWaypoints, pTextureID); // Creates new game AI entity

		if (aiEntity != nullptr) // Checks if the new Game AI entity is null
		{
			_aiEntities.push_back(aiEntity); // Adds the new game AI to the vector of existing game AIs
			printf("\nSUCCESS:: AI ENTITY CREATED");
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
	if (!_updateGameAI) // Checks if the game AI are not being updated
	{
		if (!_aiEntities.empty()) // Checks if any game AI exist
		{
			_updateGameAI = true;
		}
	}

	if (_aiEntities.empty() && _updateGameAI) // Checks if the AI is currently updating and if no game AI exist
	{
		_updateGameAI = false;
		printf("\nERROR:: GAME AI CANNOT BE UPDATED AS THE VECTOR OF AI ENTITIES IS EMPTY\n");
		return; 
	}

	if (!_updateGameAI) return; 

	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)  // Checks if the game AI entity is null
		{
			aiEntity->setTarget(pTargetPosition); // Updates the game AI's target
			aiEntity->update(); // Updates the game AI
		}
	}
}

/// <summary>
/// Prints the information of each AI
/// </summary>
void MyEngineSystem::getGameAIInformation()
{
	if (_aiEntities.empty()) // Checks if no game AI exist
	{
		printf("\nWARNING:: GAME AI INFORMATION CANNOT BE DISPLAYED AS THERE ARE NO GAME AI\n");
		return;
	}

	// Displaying game AI information 
	printf("\n\nGAME AI INFORMATION:");
	for (unsigned int i = 0; i < std::size(_aiEntities); i++)
	{
		if (_aiEntities.at(i) != nullptr) // Checks if the entity is null
		{
			printf("\nAI ID: %d ", i + 1);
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
	if (_aiEntities.empty()) // // Checks if no game AI exist
	{
		printf("\nERROR:: GAME AI CANNOT BE DELETED AS THE VECTOR OF AI ENTITIES EMPTY");
		return;
	}

	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr) // Checks if the game AI entity is null
		{
			delete aiEntity;
			aiEntity = nullptr;
		}
		else
		{
			printf("\ERROR:: AI ENTITY NULL\n");
		}
	}
}

void MyEngineSystem::renderGameAI(std::shared_ptr<GraphicsEngine> pGFX)
{
	if (!_updateGameAI) return; 

	if (_aiTextures.empty()) // Checks if no game AI textures exist
	{
		printf("\ERROR:: NO TEXTURES CACHED\n");
		return; 
	}

	if (pGFX != nullptr) // Checks if the graphics system esists 
	{
		for (AI* aiEntity : _aiEntities)
		{
			if (aiEntity != nullptr)  // Checks if the game AI entity is null
			{
				if (aiEntity->getIsAlive())  // Checks if the game AI entity is active/alive
				{
					SDL_Rect* rect = nullptr;
					SDL_Texture* textureToLoad = nullptr;
					rect = new  (std::nothrow) SDL_Rect({ (int)aiEntity->getCurrentPosition().x, (int)aiEntity->getCurrentPosition().y, (int)32.0f, (int)32.0f });

					if (_aiTextures.at(aiEntity->getTextureID() < std::size(_aiTextures)))  // Checks if textureID exists
					{
						textureToLoad = _aiTextures.at(aiEntity->getTextureID()); // Assigns the texture to load 
					}
					if (textureToLoad != nullptr)  // Checks if the loaded texture is null
					{
						pGFX->drawTexture(textureToLoad, rect, SDL_FLIP_NONE);  // Draws the game AI's assigned texture 
					}
					else
					{
						printf("\WARNING:: TEXTURE TO LOAD IS NULL\n");
					}

					if (rect != nullptr)
					{
						delete rect;
						rect = nullptr;
					}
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


