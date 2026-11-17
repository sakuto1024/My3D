#include "Player.h"
#include <assert.h>
#include "Stage.h"
#include "Goblin.h"
#include "Camera.h"
#include "Pad.h"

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
	// アニメーション再生
	animator->Update();

	stateInst->Update();

	// 地面との当たり判定
	Stage* stage = FindGameObject<Stage>();
	VECTOR3 pushVec = stage->CollideSphere(position + VECTOR3(0, 60, 0), 50);
	position += pushVec;
	//もう一回やる
	pushVec = stage->CollideSphere(position + VECTOR3(0, 60, 0), 50);
	position += pushVec;

	VECTOR3 hitPos;
	if (stage->CollideRay(position + VECTOR3(0, 20, 0), position + VECTOR3(0, -1000, 0), &hitPos)) {
		position = hitPos;
	}
	////カメラ位置は、回ってないプレイヤーとの相対位置＊プレイヤーの回転 ＋ プレイヤーの座標
	//VECTOR3 camPos = VECTOR3(0, 350, -500) * MGetRotY(rotation.y) + position;
	//SetCameraPositionAndTarget_UpVecY(camPos, position + VECTOR3(0, 250, 0));

	Camera* cam = FindGameObject<Camera>();
	cam->SetPlayerPosition(position);
}

void Player::Draw()
{
	Object3D::Draw();
	// サーベルを表示
	int wp = MV1SearchFrame(hModel, "wp");
	MATRIX m = MV1GetFrameLocalWorldMatrix(hModel, wp);
	MV1SetMatrix(hWeapon, m);
	MV1DrawModel(hWeapon);

	if (not ObjectManager::ShadowDrawing()) {

		VECTOR3 p = VECTOR3(0, 0, 0) * m;
		VECTOR3 p2 = VECTOR3(0, -100, 0) * m;
		DrawLine3D(p2, p, GetColor(255, 0, 0));

		//DrawSphere3D(position + VECTOR3(0, 60, 0), 50, 20, GetColor(255, 0, 0), GetColor(255, 0, 0), 0);

		DrawFormatString(400, 100, GetColor(255, 255, 255), "Player %f, %f, %f", position.x, position.y, position.z);
	}
}

void Player::ChangeState(State st)
{
	if (state != st) {
		if (stateInst != nullptr) {
			delete stateInst;
		}
		switch (st) {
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
	for (auto g : gobs) {
		if (g->PlayerAttack(p, p2)) {
			Camera* cam = FindGameObject<Camera>();

		
		}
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
	Pad* pad = FindGameObject<Pad>();
	float lx = pad->LStickX();
	float ly = pad->LStickY();

	if (lx != 0.0f || ly != 0.0f) //スティックを入れた
	{
		float angle = atan2f(lx, ly);
		Camera* cam = FindGameObject<Camera>();
		VECTOR3 vel = cam->Forward() * MGetRotY(angle) * 5.0f; //進むベクトル
		VECTOR3 forward = VECTOR3(0, 0, 1) * MGetRotY(player->rotation.y); //今の、前ベクトル
		VECTOR3 velNorm = vel.Normalize();
		float c = velNorm.Dot(forward);
		if (c >= cos(30.0f * DegToRad))
		{
			player->position += vel;
			player->rotation.y = atan2f(vel.x, vel.z);
		}
		else
		{
			VECTOR3 right = VECTOR3(1, 0, 0) * MGetRotY(player->rotation.y);
			float c = velNorm.Dot(right);
			if (c > 0)
			{
				player->rotation.y += 30.0f * DegToRad;
			}
			else
			{
				player->rotation.y -= 30.0f + DegToRad;
			}
		}
		
		player->animator->Play(Player::aRun);
	}
	else { //スティックを倒してない
		player->animator->Play(Player::aStand);
	}
	if (pad->PushTrigger(Pad::ATTACK)) {
		player->ChangeState(Player::sAttack1);

		Camera* cam = FindGameObject<Camera>();
		cam->Delay();
	}
	
	//if (CheckHitKey(KEY_INPUT_D)) {
	//	//player->rotation.y += 3.0f * DegToRad;
	//}
	//if (CheckHitKey(KEY_INPUT_A)) {
	////	player->rotation.y -= 3.0f * DegToRad;
	//}
	//if (CheckHitKey(KEY_INPUT_W)) {
	//	//Camera* camera = FindGameObject<Camera>();
	//	//player->position += camera->Forward() * 5.0f;
	//	//		position.x += sinf(rotation.y) * 5.0f;
	//	//		position.z += cosf(rotation.y) * 5.0f;

	//	//VECTOR3 velocity = VECTOR3(sinf(rotation.y), 0, cosf(rotation.y))*5.0f;
	//	//VECTOR3 velocity = VECTOR3(0, 0, 5) * MGetRotY(player->rotation.y);
	//	//↑回ってない時の移動ベクトル × 回転行列
	//	//player->position += velocity;
	//	
	//}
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
	if (frame <= 3.5) {

		//  frameが3.5までの時に100踏み込む
		Goblin* g = FindTarget();
	
		if (g != nullptr) {
			VECTOR3 v = g->GetPosition() - player->GetPosition();
			v = v.Normalize();
			VECTOR3 playerTarget = g->GetPosition() - v * 100.0f;
			float rate = frame / 3.5f;  //rateは0.0～1.0になる
			player->position = (playerTarget - player->position) * rate + player->position;
			player->rotation.y = atan2(v.x, v.z);
		}
		else {
			VECTOR3 playerTarget = player->position + player->Forward() * 100.0f;
			float rate = frame / 3.5f;  //rateは0.0～1.0になる
			player->position = (playerTarget - player->position) * rate + player->position;
		}
	}

	if (frame >= 3.5f && frame <= 8.5f) {
		player->Attack();
	}
	if (player->animator->IsFinish()) {
		player->ChangeState(Player::sNormal);
	}
	else if (player->animator->GetCurrentFrame() >= 8.5f) {
		if (CheckHitKey(KEY_INPUT_SPACE)) {
			player->ChangeState(Player::sAttack2);
		}
	}
}

PlayerAttack2::PlayerAttack2(Player* parent) : PlayerStateBase(parent)
{
	player->animator->Play(Player::aAttack2);
}

PlayerAttack2::~PlayerAttack2()
{
}

void PlayerAttack2::Update()
{
	player->Attack();
	if (player->animator->IsFinish()) {
		player->ChangeState(Player::sNormal);
	}
	else if (player->animator->GetCurrentFrame() >= 8.5f) {
		if (CheckHitKey(KEY_INPUT_SPACE)) {
			player->ChangeState(Player::sAttack3);
		}
	}
}

PlayerAttack3::PlayerAttack3(Player* parent) : PlayerStateBase(parent)
{
	player->animator->Play(Player::aAttack3);
}

PlayerAttack3::~PlayerAttack3()
{
}

void PlayerAttack3::Update()
{
	player->Attack();
	if (player->animator->IsFinish()) {
		player->ChangeState(Player::sNormal);
	}
}

Goblin* PlayerStateBase::FindTarget()
{
	Goblin* ret = nullptr;

	float minDist = 300.0f;
	std::list<Goblin*> gobs = FindGameObjects<Goblin>();

	for (Goblin* g : gobs) {
		//条件に合ったものを探して、retに代入する
	
		//近いもので、視野内
		VECTOR3 v = g->GetPosition() - player->GetPosition();

		if (v.Size() < minDist) {
			float ang = player->Forward().Dot(v.Normalize());
			if (ang >= cosf(30.0f * DegToRad)) {
				minDist = v.Size();
				ret = g;
			}
		}
	}
	return ret;
}
