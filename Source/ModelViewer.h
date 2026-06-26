#pragma once
#include "../Library/SceneBase.h"
#include "Object3D.h"


class ModelViewer : public SceneBase
{
public:
	ModelViewer();
	~ModelViewer();

	void Draw() override;

private:
	int hModel;
	//VECTOR3 rotation;
	MATRIX mat;
};