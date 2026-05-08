#pragma once
#include "Object3D.h"
#include "Animator.h"

class Capsule {
public:
	VECTOR3 top;
	VECTOR3 bottom;
	float radius;
	Capsule(VECTOR3 p1, VECTOR3 p2, float rad) {
		top = p1;
		bottom = p2;
		radius = rad;
	}
};

class Goblin : public Object3D
{
public:
	Goblin(VECTOR3 pos, float rotY);
	~Goblin();
	void Update() override;
	void Draw() override;
	bool PlayerAttack(VECTOR3 pos1, VECTOR3 pos2);
private:
	Animator* animator;
	Capsule* capsule;

	enum State {
		sNormal, //通常状態
		sChase,  //プレイヤーを追う
		sDamage, //ダメージ
	};

	State state;
	void UpdateNormal();
	void UpdateChase();
	void UpdateDamage();


	enum AnimID {
		aStand,
		aRun,
		aDamage
	};
};


