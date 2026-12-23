#pragma once
#include "Object3D.h"
#include "MagicBullet.h"



class CapsuleE {
public:
	VECTOR3 top;
	VECTOR3 bottom;
	float radius;
	CapsuleE(VECTOR3 p1, VECTOR3 p2, float rad) {
		top = p1;
		bottom = p2;
		radius = rad;
	}
};

class CollideSphereE
{
public:
	VECTOR3 position;
	float radius;
	CollideSphereE(VECTOR3 pos, float r)
	{
		position = pos;
		radius = r;
	}
};

class Enemy : public Object3D
{
public:
	Enemy(VECTOR3 pos, float rotY);
	~Enemy();

	void Update() override;
	void Draw() override;

	bool CheckBulletHitCharacter(VECTOR3 bPos, float bRad);
	void OnDamage(float dmg);

	void UpdateWait(float deltaTime);
	void UpdateWindup(float deltaTime);
	void UpdateAttacking(float deltaTime);
	void UpdateRecovery(float deltaTime);

	void UpdateAimToPlayer(float deltaTime);
	MagicBullet* FindThreateningBullet();

	bool IsAlive() { return isAlive; }
	void Dead() { isAlive = false; }

	float GetHealth() const { return health; }
	float GetMaxHealth() const { return maxHP_; }

private:
	CapsuleE* capsule;
	CollideSphereE* collideSphereE;
	VECTOR3 spawnPoint;

	enum class AttackState
	{
		WAIT,
		WINDUP,
		ATTACKING,
		RECOVERY
	};
	AttackState attackState;
	float stateTimer;

	enum class MoveState
	{
		APPROACH,
		RETREAT,
		STRAFE,
		STOP,
		DODGE
	};

	MoveState moveState;
	VECTOR3 velocity;
	float strafeTimer;
	int strafeDir;
	int changeStrafeDirTime;

	VECTOR3 dodgeDirection;
	float dodgeTimer;
	float dodgeCooldownTimer;

	void UpdateMovement(float deltaTime);
	void StartDodge(MagicBullet* bullet);

	float health;
	float maxHP_;
	bool isAlive;
};
