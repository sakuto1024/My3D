#pragma once
#include "Object3D.h"

class EnemyBullet : public Object3D
{
public:
	EnemyBullet(VECTOR3 pos, VECTOR3 rot, VECTOR3 vel, float r, float lt);
	~EnemyBullet();

	void Update() override;
	void Draw() override;

private:
	VECTOR3 velocity;
	float speed;
	VECTOR3 direction;
	float radius;
	float lifeTime;

	void UpdateHoming(float deltaTime);
};
