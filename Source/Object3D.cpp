#include "Object3D.h"

Object3D::Object3D()
{
	hModel = -1;
	scale = VECTOR3(1, 1, 1);
}

Object3D::~Object3D()
{
	if (hModel > 0) {
		MV1DeleteModel(hModel);
		hModel = -1;
	}
}

void Object3D::Draw()
{
//	MV1SetRotationXYZ(hModel, rotation);
//	MV1SetPosition(hModel, position);

	MATRIX mRotX = MGetRotX(rotation.x);
	MATRIX mRotY = MGetRotY(rotation.y);
	MATRIX mRotZ = MGetRotZ(rotation.z);
	MATRIX mTrans = MGetTranslate(position);
	MATRIX mScale = MGetScale(scale);

	MATRIX mat = mScale * mRotZ * mRotX * mRotY * mTrans; // ‰ñ‚µ‚Ä‚©‚çˆÚ“®
	MV1SetMatrix(hModel, mat);
	MV1DrawModel(hModel);
}

VECTOR3 Object3D::Forward()
{
	return VECTOR3(0, 0, 1) * MGetRotY(rotation.y);
}
