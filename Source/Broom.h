#pragma once
#include "Object3D.h"

class Broom;

class Broom : public Object3D
{
public:
	Broom(VECTOR3 pos);
	~Broom();
	void Update() override;
	void Draw() override;

	void UpdateNormalFlight(float deltaTime);
	void UpdateBoostFlight(float deltaTime);

	float GetCurrentMaxSpeed();

	bool isBoosted();
	VECTOR3 GetRotation();

	VECTOR3 Forward();

private:
	//速度ベクトル
	VECTOR3 velocity;
	//加速度
	float acceleration;
	//減速度
	float deceleration;

	float currentMaxSpeed;

	enum FlightState
	{
		NORMAL,
		BOOST
	};

	FlightState flightState;

protected:
	Broom* broom;

};