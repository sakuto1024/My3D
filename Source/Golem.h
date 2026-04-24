#pragma once
#include "Object3D.h"
#include "Animator.h"


class Golem : public Object3D
{
public:
	Golem(VECTOR3 pos, float rotY);
	~Golem();
	void Update() override;
private:
	Animator* animator;
	enum State {
		sNormal, //通常状態
		sDamage,
	};

	State state;
	void UpdateNormal();
	void UpdateDamage();

	enum AnimID {
		aStand,
		aDamage
	};
};


