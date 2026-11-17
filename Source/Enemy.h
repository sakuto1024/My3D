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

class Enemy : public Object3D
{
public:
	Enemy(VECTOR3 pos, float rotY);
	~Enemy();

	void Update() override;
	void Draw() override;

	bool CheckBulletHitCharacter(VECTOR3 bPos, float bRad);
	void OnDamage(float dmg);


private:
	CapsuleE* capsule;
	VECTOR3 spawnPoint;

	float health;

};
