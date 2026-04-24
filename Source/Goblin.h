#pragma once
#include "Object3D.h"
#include "Animator.h"


class Goblin : public Object3D
{
public:
	Goblin(VECTOR3 pos, float rotY);
	~Goblin();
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


