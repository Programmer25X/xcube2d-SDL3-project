#include "MyEngineSystem.h"


/* ==========================================
* // AI Methods 
* ========================================== 
*/

AI::AI()
{

}

AI::AI(const Vector2f& pPosition, const Vector2f& pTarget, const std::vector<Vector2f> pPatrolWaypoints, const unsigned int pTextureID, const float pSpriteSize, const float pMovementSpeed, const AI_States& pState)
{
	_isAlive = true;
	_currentHealth = _maxHealth;
	_currentPosition = pPosition;
	_targetPosition = pTarget;
	for (const Vector2f& waypoint : pPatrolWaypoints) { _waypoints.push(waypoint); } // Adding each waypoint to the queue
	_movementSpeed = std::abs(pMovementSpeed); // The absolute value prevents speed from being negative, as speed is a scalar quantity. 
	_currentState = pState;
	_textureID = pTextureID;
	_spriteSize = pSpriteSize; 
}

/// <summary>
/// Updates the AI entity's behaviour during runtime
/// </summary>
void AI::update()
{
	determineState(); // Decision Logic 
	manageStates(); // Finite-State Machine 
}

/// <summary>
/// // AI entity's finite-state machine (FSM). States can be added and removed from this if needed
/// </summary>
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

/// <summary>
/// The decision logic that determines the AI entity's behaviour. Conditions and states can be added or removed if needed
/// </summary>
void AI::determineState()
{
	if (!_isAlive) return; 

	if (calculateDistanceFromPlayer() <= _proximityRange)
	{
		if (_currentHealth > _maxHealth * 0.25f)
		{
			_currentState = AI_States::Chase;
			return;
		}
		else if (_currentHealth <= _maxHealth * 0.25f)
		{
			_currentState = AI_States::Flee;
			return;
		}
	}
	
	if (_currentState == AI_States::Idle)
	{
		_currentState = AI_States::Patrol;
		return;
	}

	_currentState = AI_States::Idle; return;
}

/// <summary>
/// Allows the AI entity to move between the defined waypoints. This was implimented by creating a circular queue of waypoints
/// </summary>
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

/// <summary>
/// Calculates and the gets distance from the player character, and this is calculated by using Pythagoras' Theorem
/// </summary>
/// <returns></returns>
const float AI::calculateDistanceFromPlayer() const
{
	// Using Pythagoras to calculate the distance between game AI entity and target
	float dx = _targetPosition.x - _currentPosition.x;
	float dy = _targetPosition.y - _currentPosition.y;
	float distance = SDL_sqrtf((dx * dx) + (dy * dy));
	return distance; 
}

/// <summary>
/// Allows the AI entity to chase the player character
/// </summary>
void AI::chase()
{
	if (_currentPosition.x < _targetPosition.x) { _currentPosition.x += _movementSpeed; } // Move right
	if (_currentPosition.x > _targetPosition.x) { _currentPosition.x -= _movementSpeed; } // Move left
	if (_currentPosition.y < _targetPosition.y) { _currentPosition.y += _movementSpeed; } // Move down
	if (_currentPosition.y > _targetPosition.y) { _currentPosition.y -= _movementSpeed; } // Move up
}

/// <summary>
/// /// Allows the AI entity to flee from the player character
/// </summary>
void AI::flee()
{
	if (_currentPosition.x < _targetPosition.x) { _currentPosition.x -= _movementSpeed; } // Move left
	if (_currentPosition.x > _targetPosition.x) { _currentPosition.x += _movementSpeed; } // Move right
	if (_currentPosition.y < _targetPosition.y) { _currentPosition.y -= _movementSpeed; } // Move up
	if (_currentPosition.y > _targetPosition.y) { _currentPosition.y += _movementSpeed; } // Move down
}


// Getter methods

/// <summary>
/// Gets the AI entity's current x and y position
/// </summary>
/// <returns></returns>
const Vector2f AI::getCurrentPosition() const { return _currentPosition; }  

/// <summary>
/// Gets the AI entity's current x and y velocity 
/// </summary>
/// <returns></returns>
const Vector2f AI::getCurrentVelocity() const { return _currentVelocity;} 

/// <summary>
/// Gets the AI entity's x and y target position
/// </summary>
/// <returns></returns>
const Vector2f AI::getTargetPosition() const { return _targetPosition; }  

/// <summary>
/// Gets the AI entity's current movement speed
/// </summary>
/// <returns></returns>
const float AI::getMovementSpeed() const { return _movementSpeed;} 

/// <summary>
/// Gets the entity's AI proximity detecton range 
/// </summary>
/// <returns></returns>
const float AI::getProximityRange() const { return _proximityRange; }

/// <summary>
/// // Gets the AI entity's current health
/// </summary>
/// <returns></returns>
const float AI::getCurrentHealth() const { return _currentHealth; } 

/// <summary>
/// Gets the AI entity's maximum health
/// </summary>
/// <returns></returns
const float AI::getMaxHealth() const { return _maxHealth; } 

/// <summary>
/// Gets if the AI entity is alive
/// </summary>
/// <returns></returns>
const bool AI::getIsAlive() const { return _isAlive; } 

/// <summary>
/// Gets the AI entity's textureID
/// </summary>
/// <returns></returns>
const unsigned int AI::getTextureID() const { return _textureID; }
const float AI::getSpriteSize() const { return _spriteSize; }


/// <summary>
/// Gets the AI entity's current state
/// </summary>
/// <returns></returns>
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


// Setter methods

/// <summary>
/// Sets the AI entity's current movement speed
/// </summary>
/// <param name="pState"></param>
void AI::setCurrentState(const AI_States& pState) { _currentState = pState; } 

/// <summary>
/// Sets the AI entity's current x and y position
/// </summary>
/// <param name="pPosition"></param>
void AI::setCurrentPosition(const Vector2f& pPosition) { _currentPosition = pPosition;} 

/// <summary>
/// Sets the AI entity's current x and y target position
/// </summary>
/// <param name="pTargetPosition"></param>
void AI::setTarget(const Vector2f& pTargetPosition) { _targetPosition = pTargetPosition; }  

/// <summary>
/// Sets the AI entity's current x and y velocity
/// </summary>
/// <param name="pVelocity"></param>
void AI::setVelocity(const Vector2f& pVelocity) { _currentVelocity = pVelocity; } 

/// <summary>
///  Sets the AI entity's current movement speed - the absolute value prevents speed from being negative, as it is a scalar quantity 
/// </summary>
/// <param name="pMovementSpeed"></param>
void AI::setMovementSpeed(const float pMovementSpeed) { _movementSpeed = std::abs(pMovementSpeed); }

/// <summary>
/// Sets the AI entity's proximity detection range - the absolute value prevents proximity range from being negative, as it is a scalar quantity
/// </summary>
/// <param name="pProximityRange"></param>
void AI::setProximityRange(const float pProximityRange) { _proximityRange = std::abs(pProximityRange); } 

/// <summary>
///  Sets the AI entity's current health
/// </summary>
/// <param name="pCurrentHealth"></param>
void AI::setCurrentHealth(const float pCurrentHealth) { _currentHealth = pCurrentHealth; }

/// <summary>
/// Sets the AI entity's maximum health
/// </summary>
/// <param name="pMaxHealth"></param>
void AI::setMaxHealth(const float pMaxHealth) { _maxHealth = pMaxHealth; }

/// <summary>
/// // Sets if the AI entity us alive
/// </summary>
/// <param name="pIsAlive"></param>
void AI::setIsAlive(const bool pIsAlive) { _isAlive = pIsAlive; }

/// <summary>
/// Sets the AI entity's textureID
/// </summary>
/// <param name="pTextureID"></param>
void AI::setTextureID(const unsigned int pTextureID) { _textureID = pTextureID; }

void AI::setSpriteSize(const float pSpriteSize) { _spriteSize = std::abs(pSpriteSize); }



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

/// <summary>
/// Adds and caches the textures needed for the game AI entities
/// </summary>
/// <param name="pTextures"></param>
/// <param name="pGFX"></param>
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
							printf("ERROR:: TEXTURE TO ADD IS NULL - CHECK THE BUILD DIRECTORY\n");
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

/// <summary>
/// Displays the information for the cached textures in the console
/// </summary>
void MyEngineSystem::displayCachedTexturesInformation()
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

/// <summary>
/// // Destroys the cached AI textures to prevent memory leaks 
/// </summary>
void MyEngineSystem::destroyAITextures()
{
	if (_aiTextures.empty()) // Checks if no game AI texture files are listed
	{
		printf("\nERROR:: GAME AI TEXTURES CANNOT BE DELETED AS THE VECTOR OF TEXTURES EMPTY\n");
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
			printf("\nERROR:: AI TEXTURE NULL\n");
		}
	}

	if (_aiSurfaceFileNames.empty()) // Checks if no game AI textures exists 
	{
		printf("\nERROR:: GAME AI TEXTURES CANNOT BE LISTED AS THE VECTOR OF TEXTURES EMPTY\n");
		return; 
	}

	_aiTextures.erase(_aiTextures.begin(), _aiTextures.end()); // Clears the _aiTextures vector
	_aiSurfaceFileNames.erase(_aiSurfaceFileNames.begin(), _aiSurfaceFileNames.end()); // Clears the _aiSurfaceFileNames vector

	printf("\nSUCCESS:: AI TEXTURES DELETED\n\n"); 
}


void MyEngineSystem::createGameAI(const unsigned int pNumberOfAI, const std::vector<Vector2f>& pStartPositions, const Vector2f& pTarget, const std::vector<Vector2f> pWaypoints, const unsigned int pTextureID, const float pSpriteSize, const float pMovementSpeed, const AI_States& pState)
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
		displayCachedTexturesInformation(); // Displays cached texture information to the user
		return;
	}

	for (unsigned int i = 0; i < pNumberOfAI; i++)
	{
		AI* aiEntity = new (std::nothrow) AI(pStartPositions[i], pTarget, pWaypoints, pTextureID, pSpriteSize, pMovementSpeed, pState); // Creates new game AI entity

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
/// Updates AI inside the game loop, updating their current target and behaviours if needed
/// </summary>
/// <param name="pGFX"></param>
void MyEngineSystem::updateGameAI(Vector2f& pTargetPosition)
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
/// Prints the information of each game AI entity to the console 
/// </summary>
void MyEngineSystem::displayGameAIInformation()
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
			printf("\nWARNING:: AI ENTITY NULL\n");
		}
	}
}

/// <summary>
/// Destroys each game AI entity to prevent memory leaks
/// </summary>
void MyEngineSystem::destroyGameAI()
{
	if (_aiEntities.empty()) // // Checks if no game AI exist
	{
		printf("\nERROR:: GAME AI CANNOT BE DELETED AS THE VECTOR OF AI ENTITIES EMPTY\n");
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
			printf("\nERROR:: AI ENTITY NULL\n");
		}
	}

	_aiEntities.erase(_aiEntities.begin(), _aiEntities.end()); // Clears the _aiEntities vector

	printf("\nSUCCESS:: AI ENTITIES DELETED\n");


}

/// <summary>
/// Renders each game AI entity on screen using the graphics system
/// </summary>
/// <param name="pGFX"></param>
void MyEngineSystem::renderGameAI(std::shared_ptr<GraphicsEngine> pGFX)
{
	if (!_updateGameAI) return; 

	if (_aiTextures.empty()) // Checks if no game AI textures exist
	{
		printf("\nERROR:: NO TEXTURES CACHED\n");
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
					SDL_Texture* textureToLoad = nullptr;
					SDL_Rect rect = {(int)aiEntity->getCurrentPosition().x, (int)aiEntity->getCurrentPosition().y, (int)32.0f, (int)32.0f };

					if (_aiTextures.at(aiEntity->getTextureID() < std::size(_aiTextures)))  // Checks if textureID exists
					{
						textureToLoad = _aiTextures.at(aiEntity->getTextureID()); // Assigns the texture to load 
					}
					if (textureToLoad != nullptr)  // Checks if the loaded texture is null
					{
						pGFX->drawTexture(textureToLoad, &rect, SDL_FLIP_NONE);  // Draws the game AI's assigned texture 
					}
					else
					{
						printf("\nWARNING:: TEXTURE TO LOAD IS NULL\n");
					}

				}
			}
			else
			{
				printf("\nWARNING:: AI ENTITY NULL\n");
			}
		}
	}
	else
	{
		printf("\nERROR:: GRAPHICS ENGINE NULL\n");
	}
}

void MyEngineSystem::renderAIHealthBars(std::shared_ptr<GraphicsEngine> pGFX)
{
	if (!_updateGameAI) return;

	if (pGFX == nullptr)
	{
		printf("\nERROR:: GRAPHICS ENGINE NULL\n");
		return;
	}

	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			if (aiEntity->getIsAlive())
			{
				SDL_Rect hpBar({ 0, 0, 0, 0 });
				SDL_Color hpBarColour = { 0, 255, 0, 0 };
				hpBar.w = aiEntity->getSpriteSize() * aiEntity->getCurrentHealth() / 100.0f;
				hpBar.x = aiEntity->getCurrentPosition().x;
				hpBar.y = aiEntity->getCurrentPosition().y - 10.0f;

				if (aiEntity->getCurrentHealth() > aiEntity->getMaxHealth() * 0.5f) hpBarColour = { 0, 255, 0, 255 }; // Green
				else if (aiEntity->getCurrentHealth() <= aiEntity->getMaxHealth() * 0.5f && aiEntity->getCurrentHealth() > aiEntity->getMaxHealth() * 0.25f) hpBarColour = { 255, 255, 0, 255 }; // Amber/Yellow
				else hpBarColour = { 255, 0, 0, 255 }; // Red

				pGFX->drawRect(&hpBar, hpBarColour);
			}
		}
		else
		{
			printf("\nWARNING:: AI ENTITY NULL\n");
		}

	}
}

void MyEngineSystem::detectGameAIDamageCollisons(std::vector<Vector2f>& pDamageObjectPositions)
{
	if (pDamageObjectPositions.empty())
	{
		printf("\nWARNING:: VECTOR OF DAMAGE OBJECTS IS EMPTY\n");
		return; 
	}

	for (AI* aiEntity : _aiEntities)
	{
		if (aiEntity != nullptr)
		{
			if (aiEntity->getIsAlive())
			{
				const SDL_FRect AI_RECT = { aiEntity->getCurrentPosition().x, aiEntity->getCurrentPosition().y, aiEntity->getSpriteSize(), aiEntity->getSpriteSize() };
				 
				for (const Vector2f& DAMAGE_OBJECT : pDamageObjectPositions)
				{
					const SDL_FRect DAMAGE_OBJECT_RECT = { DAMAGE_OBJECT.x, DAMAGE_OBJECT.y, 32.0f, 32.0f };

					if (SDL_HasRectIntersectionFloat(&AI_RECT, &DAMAGE_OBJECT_RECT))
					{
						aiEntity->setCurrentHealth(aiEntity->getCurrentHealth() - 2.0f);

						if (aiEntity->getCurrentHealth() <= 0.0f)
						{
							aiEntity->setIsAlive(false); 
						}
					}
				}
			}
		}
	}
}


