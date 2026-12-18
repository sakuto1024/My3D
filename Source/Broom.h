#pragma once
#include "Object3D.h"
#include <vector>

class HitSphereP
{
public:
	VECTOR3 position;
	float radius;
	HitSphereP(VECTOR3 pos, float r)
	{
		position = pos;
		radius = r;
	}
};


class Broom;
class Enemy;
class MagicBase;

class Broom : public Object3D
{
public:
	Broom(VECTOR3 pos);
	~Broom();
	void Update() override;
	void Draw() override;

	void UpdateGround(float deltaTime);
	void UpdateFalling(float deltaTime);
	void UpdateRiding(float deltaTime);

	void UpdateNormalFlight(float deltaTime);
	void UpdateBoostFlight(float deltaTime);

	void UpdateDead(float deltaTime);

	float GetCurrentMaxSpeed();

	bool isBoosted();
	VECTOR3 GetRotation();

	VECTOR3 Forward();

	bool CheckHitEnemyBullet(VECTOR3 bPos, float radius);
	void OnDamage(float dmg);
	void Dead();
	bool IsAlive() { return isAlive; }
	bool IsDeathAnimationFinished();

	float GetHealth() { return health; }
	float GetMaxHealth();
	float GetMP() { return mp; }
	float GetMaxMP();
	Enemy* GetLockOnTarget() const { return lockOnTarget; }

private:
	//速度ベクトル
	VECTOR3 velocity;
	//加速度
	float acceleration;
	//減速度
	float deceleration;

	float currentMaxSpeed;

	enum class MoveState
	{
		GROUND,
		FALLING,
		RIDING,
		MOVE_STATE_MAX
	};
	MoveState moveState;

	enum class FlightState
	{
		NORMAL,
		BOOST,
		FLIGHT_STATE_MAX
	};
	FlightState flightState;

	enum class AttackState
	{
		IDLE,
		CASTING,
		ACTIVE,
		RECOVERY
	};
	AttackState attackState_;

	void UpdateAttackState(float deltaTime);

	HitSphereP* hitSphereP;

	bool isAlive;
	float health;

	float mp;
	float mpRegenDelayTimer;
	float attackCooldownTimer;

	void UpdateMP(float deltaTime);
	void UpdateAttack(float deltaTime);
	void UpdateMagicSelection();

	Enemy* lockOnTarget;

	//MagicBase* currentMagic_;
	std::vector<MagicBase*> magics_;
	int currentMagicIndex;

protected:
	Broom* broom;

};