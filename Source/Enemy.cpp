#include "Enemy.h"
#include <assert.h>

Enemy::Enemy(VECTOR3 pos, float rotY)
{
	hModel = MV1LoadModel("data/models/Character/RedGoblin/RedGoblin.mv1");
	assert(hModel > 0);
	int root = MV1SearchFrame(hModel, "root");
	MV1SetFrameUserLocalMatrix(hModel, root, MGetRotY(DX_PI_F));
	position = pos;
	spawnPoint = pos;
	rotation = VECTOR3(0, rotY, 0);

	capsule = new CapsuleE(VECTOR3(0, 120, 0), VECTOR3(0, 0, 0), 50);
}

Enemy::~Enemy()
{
	delete capsule;
}

void Enemy::Update()
{
}

void Enemy::Draw()
{
	Object3D::Draw();
	// カプセルを表示

	int wp = MV1SearchFrame(hModel, "wp");
	MATRIX m = MV1GetFrameLocalWorldMatrix(hModel, wp);

	VECTOR3 p1 = (capsule->top + position);
	VECTOR3 p2 = (capsule->bottom + position);

	DrawCapsule3D(p1, p2, capsule->radius, 10, COL_RED, COL_RED, FALSE);
}
