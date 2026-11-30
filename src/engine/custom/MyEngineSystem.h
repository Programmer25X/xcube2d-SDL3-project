#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../GameMath.h"
#include "../EngineCommon.h"

class MyEngineSystem
{
	friend class XCube2Engine;
	private:

	public:
};

enum class AI_States {Idle, Patrol, Chase, Flee};

class AI
{
	private:
		AI_States _currentState = AI_States::Idle;
		Vector2f _currentPosition = {};
		Vector2f _velocity = {};
		float movementSpeed = 10.0f;

	public:
		void update();
		void manageStates();
		void chase(const Vector2f& pTargetPosition);
		void flee(const Vector2f& pFleePosition);
		void patrol();

		const std::string getCurrentState() const;
		const Vector2f getCurrentPosition() const;

		void setState(const AI_States& pState); 
};

#endif