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

private:
	//速度ベクトル
	VECTOR3 velocity;
	//加速度
	float acceleration;
	//減速度
	float deceleration;

protected:
	Broom* broom;

};