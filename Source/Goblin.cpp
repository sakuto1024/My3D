#include "Goblin.h"
#include <assert.h>
#include "Stage.h"
#include "Player.h"
#include "DxLib.h"

namespace
{
	float SEARCH_PLAYER_DISTANCE = 2000.0f * 2000.0f;
	float FPS = 60.0f;

	const float STAGE_MAX_X = 6100.0f;
	const float STAGE_MIN_X = -5300.0f;
	const float STAGE_MAX_Z = 4800.0f;
	const float STAGE_MIN_Z = -6600.0f;

}


Goblin::Goblin(VECTOR3 pos, float rotY)
{
	hModel = MV1LoadModel("data/models/Character/Goblin/Goblin.mv1");
	assert(hModel > 0);
	int root = MV1SearchFrame(hModel, "root");
	MV1SetFrameUserLocalMatrix(hModel, root, MGetRotY(DX_PI_F));
	position = pos;
	rotation = VECTOR3(0, rotY, 0);

	animator = new Animator(hModel);
	animator->AddFile(aStand, "data/models/Character/Goblin/Anim_Neutral.mv1", true);
	animator->AddFile(aDamage, "data/models/Character/Goblin/Anim_Damage.mv1", true);
	animator->Play(aStand);

	//SetCameraPositionAndTarget_UpVecY(VECTOR3(0, 200, -400), VECTOR3(0, 200, -100));

	//velocity = VECTOR3(0, 0, 0);

	//cRot = VECTOR3(0, 0, 0);
}

Goblin::~Goblin()
{
}

void Goblin::Update()
{
	animator->Update();
	switch (state)
	{
	case sNormal:
		UpdateNormal();
		break;
	case sDamage:
		UpdateDamage();
		break;
	}
}

void Goblin::UpdateNormal()
{
	if (CheckHitKey(KEY_INPUT_UP))
	{
		state = sDamage;
		animator->Play(sDamage);
	}
}

void Goblin::UpdateDamage()
{
	if (animator->IsFinish())
	{
		state = sNormal;
		animator->Play(aStand);
	}
}


