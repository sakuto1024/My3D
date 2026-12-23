#pragma once
#include "Object3D.h"
#include <vector>
#include "MagicBase.h"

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
	float GetCurrentAcceleration() const;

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
	MagicActionRestriction GetCurrentMagicRestriction() const;

	MagicBase* GetCurrentMagic() const { return magics_[currentMagicIndex]; }

private:
	//速度ベクトル
	VECTOR3 velocity;
	//加速度
	float acceleration;
	//減速度
	float deceleration;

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

	enum class MagicAttackState
	{
		IDLE,
		CASTING,
		ACTIVE,
		RECOVERY
	};
	MagicAttackState magicAttackState_;

	float magicAttackStateTimer_;

	float mp;
	float mpRegenDelayTimer;

	std::vector<MagicBase*> magics_;
	int currentMagicIndex;

	MagicBase* activeMagic_;

	Enemy* lockOnTarget;

	HitSphereP* hitSphereP;

	bool isAlive;
	float health;

	void UpdateMP(float deltaTime);
	void UpdateAttack(float deltaTime);
	void UpdateMagicIdle(float deltaTime);
	void UpdateCasting(float deltaTime);
	void UpdateRecovery(float deltaTime);
	void ExecuteMagic();
	void CancelMagic();
	void UpdateMagicSelection();

protected:
	Broom* broom;

};