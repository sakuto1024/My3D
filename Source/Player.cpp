#include "Player.h"
#include <assert.h>
#include "Stage.h"
#include "Goblin.h"

Player::Player(VECTOR3 pos, float rotY)
{
	SetCameraPositionAndTarget_UpVecY(VECTOR3(0, 350, -500), VECTOR3(0, 250, 0));
	hModel = MV1LoadModel("data/models/Character/Player/PC.mv1");
	assert(hModel > 0);
	int root = MV1SearchFrame(hModel, "root");
	MV1SetFrameUserLocalMatrix(hModel, root, MGetRotY(DX_PI_F));
	position = pos;
	rotation = VECTOR3(0, rotY, 0);

	animator = new Animator(hModel);
	animator->AddFile(aRun, "data/models/Character/Player/Anim_Run.mv1", true);
	animator->AddFile(aStand, "data/models/Character/Player/Anim_Neutral.mv1", true);
	animator->AddFile(aAttack1, "data/models/Character/Player/Anim_Attack1.mv1", false);
	animator->AddFile(aAttack2, "data/models/Character/Player/Anim_Attack2.mv1", false);
	animator->AddFile(aAttack3, "data/models/Character/Player/Anim_Attack3.mv1", false);
	animator->Play(aStand);

	state = sNormal;
	stateInst = new PlayerNormal(this);

	hWeapon = MV1LoadModel("data/models/Character/Weapon/Sabel/Sabel.mv1");
	assert(hWeapon > 0);
}

Player::~Player()
{
}

void Player::Update()
{
	//アニメーション再生
	animator->Update();

	stateInst->Update();

	

	// 地面との当たり判定
	Stage* stage = FindGameObject<Stage>();
	VECTOR3 hitPos;
	if (stage->CollideRay(position + VECTOR3(0, 1000, 0), position + VECTOR3(0, -1000, 0), &hitPos)) {
		position = hitPos;
	}

	//カメラ位置は、回ってないプレイヤーとの相対位置＊プレイヤーの回転 ＋ プレイヤーの座標
	VECTOR3 camPos = VECTOR3(0, 350, -500) * MGetRotY(rotation.y) + position;
	SetCameraPositionAndTarget_UpVecY(camPos, position+VECTOR3(0, 250, 0));
}

void Player::Draw()
{
	Object3D::Draw();
	// サーベルを表示
	int wp = MV1SearchFrame(hModel, "wp");
	MATRIX m = MV1GetFrameLocalWorldMatrix(hModel, wp);
	MV1SetMatrix(hWeapon, m);
	MV1DrawModel(hWeapon);

	VECTOR3 p = VECTOR3(0, 0, 0) * m;
	VECTOR3 p2 = VECTOR3(0, -100, 0) * m;
	DrawLine3D(p2, p, GetColor(255, 0, 0));
}

void Player::ChangeState(State st)
{
	if (state != st)
	{
		if (stateInst != nullptr)
		{
			delete stateInst;
		}
		switch (st)
		{
		case sNormal:
			stateInst = new PlayerNormal(this);
			break;
		case sAttack1:
			stateInst = new PlayerAttack1(this);
			break;
		case sAttack2:
			stateInst = new PlayerAttack2(this);
			break;
		case sAttack3:
			stateInst = new PlayerAttack3(this);
			break;
		}
		state = st;
	}
}

bool Player::Attack()
{
	int wp = MV1SearchFrame(hModel, "wp");
	MATRIX m = MV1GetFrameLocalWorldMatrix(hModel, wp);

	VECTOR3 p = VECTOR3(0, 0, 0) * m;
	VECTOR3 p2 = VECTOR3(0, -100, 0) * m;

	auto gobs = FindGameObjects<Goblin>();
	for (auto g : gobs)
	{
		g->PlayerAttack(p, p2);
	}

	return false;
}

PlayerNormal::PlayerNormal(Player* parent) : PlayerStateBase(parent)
{
}

PlayerNormal::~PlayerNormal()
{
}

void PlayerNormal::Update()
{
	if (CheckHitKey(KEY_INPUT_D)) {
		player->rotation.y += 3.0f * DegToRad;
	}
	if (CheckHitKey(KEY_INPUT_A)) {
		player->rotation.y -= 3.0f * DegToRad;
	}
	if (CheckHitKey(KEY_INPUT_W)) {

		player->animator->Play(1);

		//		position.x += sinf(rotation.y) * 5.0f;
		//		position.z += cosf(rotation.y) * 5.0f;

		//		VECTOR3 velocity = VECTOR3(sinf(rotation.y), 0, cosf(rotation.y))*5.0f;
		VECTOR3 velocity = VECTOR3(0, 0, 5) * MGetRotY(player->rotation.y);
		//↑回ってない時の移動ベクトル × 回転行列
		player->position += velocity;
	}

	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		player->ChangeState(Player::sAttack1);

		/*player->state = Player::sAttack1;
		delete player->stateInst;
		player->stateInst = new PlayerAttack1(player);*/
	}

}

PlayerAttack1::PlayerAttack1(Player* parent) : PlayerStateBase(parent)
{
	player->animator->Play(2);
}

PlayerAttack1::~PlayerAttack1()
{
}

void PlayerAttack1::Update()
{
	float frame = player->animator->GetCurrentFrame();
	if (frame >= 3.5f && frame <= 8.5f)
	{
		player->Attack();
	}

	if (player->animator->IsFinish())
	{
		player->ChangeState(Player::sNormal);
	}

	else if (player->animator->GetCurrentFrame() >= 8.5f)
	{
		if (CheckHitKey(KEY_INPUT_SPACE))
		{
			player->ChangeState(Player::sAttack2);
		}
	}
}

PlayerAttack2::PlayerAttack2(Player* parent) : PlayerStateBase(parent)
{
	player->animator->Play(3);
}

PlayerAttack2::~PlayerAttack2()
{
}

void PlayerAttack2::Update()
{
	player->Attack();

	if (player->animator->IsFinish())
	{
		player->ChangeState(Player::sNormal);
	}

	/*else if (player->animator->GetCurrentFrame() >= 8.5)
	{
		if (CheckHitKey(KEY_INPUT_SPACE))
		{
			player->ChangeState(Player::sAttack3);
		}
	}*/
}

PlayerAttack3::PlayerAttack3(Player* parent) : PlayerStateBase(parent)
{
	player->animator->Play(4);
}

PlayerAttack3::~PlayerAttack3()
{
}

void PlayerAttack3::Update()
{
	player->Attack();

	if (player->animator->IsFinish())
	{
		player->ChangeState(Player::sNormal);
	}
}

