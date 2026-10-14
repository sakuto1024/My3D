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
	VECTOR3 velocity;
	VECTOR3 acceleration;

protected:
	Broom* broom;

};