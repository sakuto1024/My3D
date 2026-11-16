#pragma once
#include "Object3D.h"

class MagicBullet : public Object3D
{
public:
	MagicBullet(VECTOR3 pos, VECTOR3 rot, VECTOR3 vel, float r, float lt);
	~MagicBullet();

	void Update() override;
	void Draw() override;

private:
	VECTOR3 velocity;
	VECTOR3 speed;
	float radius;
	float lifeTime;
};
