#include "Goblin.h"
#include <assert.h>
#include "Player.h"
#include "Stage.h"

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
	spawnPoint = pos;
	rotation = VECTOR3(0, rotY, 0);

	animator = new Animator(hModel);
	animator->AddFile(aStand, "data/models/Character/Goblin/Anim_Neutral.mv1", true);
	animator->AddFile(aRun, "data/models/Character/Goblin/Anim_Run.mv1", true);
	animator->AddFile(aDamage, "data/models/Character/Goblin/Anim_Damage.mv1", true);
	animator->Play(aStand);

	capsule = new Capsule(VECTOR3(0, 120, 0), VECTOR3(0, 0, 0), 50);
	state = sNormal;
}

Goblin::~Goblin()
{
	delete animator;
	delete capsule;
}

void Goblin::Update()
{
	animator->Update();
	switch (state)
	{
	case sNormal:
		UpdateNormal();
		break;
	case sChase:
		UpdateChase();
		break;
	case sGoBack:
		UpdateGoBack();
		break;
	case sDamage:
		UpdateDamage();
		break;
	}

	// 地面との当たり判定
	/*Stage* stage = FindGameObject<Stage>();
	VECTOR3 hitPos;
	if (stage->CollideRay(position + VECTOR3(0, 1000, 0), position + VECTOR3(0, -1000, 0), &hitPos)) {
		position = hitPos;
	}*/
}

void Goblin::Draw()
{
	Object3D::Draw();
	// カプセルを表示

	/*int wp = MV1SearchFrame(hModel, "wp");
	MATRIX m = MV1GetFrameLocalWorldMatrix(hModel, wp);*/

	VECTOR3 p1 = (capsule->top + position);
	VECTOR3 p2 = (capsule->bottom + position);

	DrawCapsule3D(p1, p2, capsule->radius, 10, COL_RED, COL_RED, FALSE);
}

bool Goblin::PlayerAttack(VECTOR3 pos1, VECTOR3 pos2)
{
	//線分pos1線分pos2と、capsuleの線分がcapsuleの半径より小さいか

	VECTOR3 p1 = capsule->top + position;
	VECTOR3 p2 = capsule->bottom + position;

	float dist = Segment_Segment_MinLength(pos1, pos2, p1, p2);

	if (dist < capsule->radius)
	{
		state = sDamage;
		animator->Play(aDamage);

		return true;
	}

	return false;
}

void Goblin::UpdateNormal()
{
	// Playerの気配を感じる
	Player* p = FindGameObject<Player>();
	VECTOR3 toPlayer = p->GetPosition() - position;  //自分(ゴブリン)からプレイヤーのベクトル
	if (toPlayer.Size() < 100.0f)
	{
		animator->Play(aRun);
		state = sChase;
	}
	//視野判定、半径10m、視野角60°の内側
	else if (toPlayer.Size() < 1000.0f)
	{
		//二つのベクトルaとbの長さを1にする
		VECTOR3 a = VECTOR3(0, 0, 1) * MGetRotY(rotation.y);
		VECTOR3 b = toPlayer.Normalize(); //Normalizeがベクトルの長さを1にする関数
		float ip = a.Dot(b);              // ipは内積の略
		if (ip > cos(60 * DegToRad)) 
		{
			animator->Play(aRun);
			state = sChase;
		}
	}
}

void Goblin::UpdateDamage()
{
	float frame = animator->GetCurrentFrame();

	if (frame <= 7.0f) {
		Player* p = FindGameObject<Player>();
		VECTOR3 v = p->GetPosition() - position;
		rotation.y = atan2(v.x, v.z);

		//v = v.Normalize();

		VECTOR3 target = position - Forward() * 50.0f;
		float rate = frame / 7.0f;  //rateは0.0～1.0になる
		position = (target - position) * rate + position;
	}

	if (animator->IsFinish())
	{
		state = sNormal;
		animator->Play(aStand);
	}

	if (frame >= 19.0f)
	{
		state = sNormal;
		animator->Play(aStand);
	}
}

void Goblin::UpdateChase()
{
	Player* p = FindGameObject<Player>();
	VECTOR3 toPlayer = p->GetPosition() - position;  //自分(ゴブリン)からプレイヤーのベクトル

	position += Forward() * 3.0f;
	//右にいれば、角度を増やす

	VECTOR3 right = VECTOR3(1, 0, 0) * MGetRotY(rotation.y);
	VECTOR3 b = toPlayer.Normalize();

	float ip = right.Dot(b);

	if (ip > 0)
	{
		rotation.y += 1.0f * DegToRad;
	}
	//左にいれば、角度を減らす
	else if (ip < 0)
	{
		rotation.y -= 1.0f * DegToRad;
	}

	VECTOR3 f = spawnPoint - position;
	if (f.Size() > 1000.0f) //行動範囲(テリトリー)の外
	{
		state = sGoBack;
	}
	
}

void Goblin::UpdateGoBack()
{
	VECTOR3 back = spawnPoint - position;
	position += VECTOR3(0, 0, 1) * MGetRotY(rotation.y) * 1.5f;

	VECTOR3 right = VECTOR3(1, 0, 0) * MGetRotY(rotation.y);
	VECTOR3 b = back.Normalize();

	float ip = right.Dot(b);

	if (ip > 0)
	{
		rotation.y += 1.0f * DegToRad;
	}
	//左にいれば、角度を減らす
	else if (ip < 0)
	{
		rotation.y -= 1.0f * DegToRad;
	}

	if (back.Size() < 10.0f)
	{
		animator->Play(aStand);
		state = sNormal;
	}
}


