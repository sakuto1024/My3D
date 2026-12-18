#include "Broom.h"
#include "Camera.h"
#include "Pad.h"
#include "Stage.h"
#include "NormalMagic.h"
#include "MultiMagic.h"
#include "Enemy.h"
#include "Screen.h"
#include "../ImGui/imgui.h"
#include <assert.h>
#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
	const float NORMALFLIGHT_MAX_SPEED = 1500.0f;
	const float BOOSTFLIGHT_MAX_SPEED = 2300.0f;
	const float MIN_SPEED = 100.0f;
	const float GROUND_MOVE_SPEED = 400.0f;

	const float AIR_CONTROL_ACCELERATION = 300.0f;
	const float G = 1500.55f;

	const float LOCK_ON_RANGE = 5000.0f;

	const float MAX_HEALTH = 100.0f;
	const float MAX_MP = 100.0f;
	const float MP_REGEN_SPEED = 15.0f;
	const float MP_REGEN_DELAY = 1.5f;
}

Broom::Broom(VECTOR3 pos)
{
	SetCameraPositionAndTarget_UpVecY(VECTOR3(0, 350, -500), VECTOR3(0, 250, 0));
	hModel = MV1LoadModel("data/models/Character/Bee/Bee.mv1");
	assert(hModel > 0);
	int root = MV1SearchFrame(hModel, "root");
	MV1SetFrameUserLocalMatrix(hModel, root, MGetRotY(DX_PI_F));
	position = pos;
	rotation = VECTOR3(0, 0, 0);

	velocity = VECTOR3(0, 0, 0);
	acceleration = 1000.0f;
	deceleration = 0.97f;

	moveState = MoveState::GROUND;
	flightState = FlightState::NORMAL;
	attackState_ = AttackState::IDLE;
	//currentMaxSpeed = NORMALFLIGHT_MAX_SPEED;

	hitSphereP = new HitSphereP(VECTOR3(0.0f, 120.0f, 0.0f), 50.0f);
	health = MAX_HEALTH;
	isAlive = true;

	mp = MAX_MP;
	mpRegenDelayTimer = 0.0f;
	attackCooldownTimer = 0.0f;

	lockOnTarget = nullptr;
	//currentMagic_ = new MultiMagic();
	currentMagicIndex = 0;
	magics_.push_back(new NormalMagic());
	magics_.push_back(new MultiMagic());
}

Broom::~Broom()
{
	delete hitSphereP;
	for (int i = 0; i < magics_.size(); i++)
	{
		delete magics_[i];
	}
}

void Broom::Update()
{
	float deltaTime = Time::DeltaTime();

	// 壁との当たり判定
	Stage* stage = FindGameObject<Stage>();
	VECTOR3 pushVec = stage->CollideSphere(position + VECTOR3(0, 120, 0), 50);
	position += pushVec;
	//もう一回やる
	pushVec = stage->CollideSphere(position + VECTOR3(0, 120, 0), 50);
	position += pushVec;

	if (!isAlive)
	{
		UpdateDead(deltaTime);
		Camera* cam = FindGameObject<Camera>();
		cam->SetPlayerPosition(position);
		return;
	}

	UpdateMP(deltaTime);

	switch (moveState)
	{
	case MoveState::GROUND:
		UpdateGround(deltaTime);
		break;

	case MoveState::FALLING:
		UpdateFalling(deltaTime);
		break;

	case MoveState::RIDING:
		UpdateRiding(deltaTime);
		break;
	}
	
	position += velocity * deltaTime;

	auto enemies = FindGameObjects<Enemy>();
	bool found = false;

	for (Enemy* en : enemies)
	{
		if (lockOnTarget == en && en->IsAlive())
		{
			if (VSize(en->GetPosition() - position) <= LOCK_ON_RANGE)
			{
				found = true;
			}

			break;
		}
	}

	if (!found)
	{
		lockOnTarget = nullptr;
	}

	Pad* pad = FindGameObject<Pad>();
	/*if (pad->PushTrigger(Pad::ATTACK))
	{
		if (mp >= NORMAL_MAGIC_MP_COST)
		{
			new MagicBullet(VECTOR3(position.x, position.y + 100.0f, position.z), Forward(), NORMAL_MAGIC, lockOnTarget);
			mp -= NORMAL_MAGIC_MP_COST;
			mpRegenDelayTimer = MP_REGEN_DELAY;
		}
	}*/
	
	if (pad->PushTrigger(Pad::SWITCH_MAGIC))
	{
		UpdateMagicSelection();
	}

	UpdateAttack(deltaTime);

	if (pad->PushTrigger(Pad::LOCK_ON))
	{
		if (lockOnTarget != nullptr)
		{
			lockOnTarget = nullptr;
		}
		else
		{
			Enemy* bestTarget = nullptr;
			float minScreenDistance = 9999999.9f;

			//std::list<Character*> objs = FindGameObjects<Character>();

			auto enemies = FindGameObjects<Enemy>();
			for (Enemy* en : enemies)
			{
				if (!en->IsAlive())
					continue;

				VECTOR3 enCenter = en->GetPosition();
				VECTOR3 myCenter = position;

				float worldDistance = VSize(enCenter - myCenter);
				if (worldDistance > LOCK_ON_RANGE)
					continue;

				if (CheckCameraViewClip(enCenter))
					continue;

				VECTOR3 screenPos = ConvWorldPosToScreenPos(enCenter);
				VECTOR3 screenCenter = VECTOR3(Screen::WIDTH / 2.0f, Screen::HEIGHT / 2.0f, 0.0f);

				float dx = screenCenter.x - screenPos.x;
				float dy = screenCenter.y - screenPos.y;
				float screenDistance = dx * dx + dy * dy;

				if (screenDistance < minScreenDistance)
				{
					minScreenDistance = screenDistance;
					bestTarget = en;
				}
			}


			if (bestTarget != nullptr)
			{
				lockOnTarget = bestTarget;
			}
		}
	}

	if (lockOnTarget != nullptr)
	{
		ImGui::Begin("LockOnTarget");
		ImGui::Text("position: X: %.2f, Y: %.2f, Z: %.2f", lockOnTarget->GetPosition().x,
			lockOnTarget->GetPosition().y,
			lockOnTarget->GetPosition().z);
		ImGui::End();
	}


	//ImGui::Begin("maxSpeed");
	//ImGui::Text("CurrentMaxSpeed: %.2f", maxSpeed);
	//ImGui::Text("Current Velocity: X: %.2f, Y: %.2f, Z: %.2f", velocity.x, velocity.y, velocity.z);
	//InGui::Text("velNorm : %.2f", )
	//ImGui::End();

	ImGui::Begin("rotation");
	ImGui::Text("position: X: %.2f, Y: %.2f, Z: %.2f", position.x, position.y, position.z);
	ImGui::Text("rotation: X: %.2f, Y: %.2f, Z: %.2f", rotation.x * (180 / DX_PI_F), rotation.y * (180 / DX_PI_F), rotation.z * (180 / DX_PI_F));
	ImGui::Text("velocity: X: %.2f, Y: %.2f, Z: %.2f", velocity.x, velocity.y, velocity.z);
	ImGui::Text("HP: %.2f", health);
	ImGui::Text("MP: %.2f", mp);
	ImGui::End();

	Camera* cam = FindGameObject<Camera>();
	cam->SetPlayerPosition(position);
}

void Broom::Draw()
{
	Object3D::Draw();

	/*VECTOR3 pos = hitSphereP->position + position;
	float r = hitSphereP->radius;

	DrawSphere3D(pos, r, 10, GetColor(255, 0, 0), GetColor(255, 0, 0), FALSE);*/
}

void Broom::UpdateGround(float deltaTime)
{
	// 地面との当たり判定
	Stage* stage = FindGameObject<Stage>();
	VECTOR3 hitPos;
	if (stage->CollideRay(position + VECTOR3(0, 120, 0), position + VECTOR3(0, -10, 0), &hitPos)) {
		position = hitPos;
	}
	else
	{
		moveState = MoveState::FALLING;
		return;
	}

	Pad* pad = FindGameObject<Pad>();
	float lx = pad->LStickX();
	float ly = pad->LStickY();

	if (lx != 0.0f || ly != 0.0f) //スティックを入れた
	{
		float angle = atan2f(lx, ly);
		Camera* cam = FindGameObject<Camera>();
		VECTOR3 vel = cam->Forward() * MGetRotY(angle); //進むベクトル
		
		velocity = vel * GROUND_MOVE_SPEED;
		
		VECTOR3 forward = VECTOR3(0, 0, 1) * MGetRotY(this->rotation.y); //今の、前ベクトル
		VECTOR3 velNorm = vel.Normalize();
		float c = velNorm.Dot(forward);
		if (c >= cos(30.0f * DegToRad))
		{
			/*this->position += vel;*/
			this->rotation.y = atan2f(vel.x, vel.z);
		}
		else
		{
			VECTOR3 right = VECTOR3(1, 0, 0) * MGetRotY(this->rotation.y);
			float c = velNorm.Dot(right);
			if (c > 0)
			{
				this->rotation.y += 30.0f * DegToRad;
			}
			else
			{
				this->rotation.y -= 30.0f * DegToRad;
			}
		}
	}
	else 
	{ //スティックを倒してない
		velocity = VECTOR3(0, 0, 0);
	}

	if (pad->PushTrigger(Pad::RIDE))
	{
		moveState = MoveState::RIDING;
	}
}

void Broom::UpdateFalling(float deltaTime)
{
	Stage* stage = FindGameObject<Stage>();
	VECTOR3 hitPos;

	Pad* pad = FindGameObject<Pad>();
	float lx = pad->LStickX();
	float ly = pad->LStickY();
	float decay = powf(0.999f, deltaTime * 60.0f);


	if (lx != 0.0f || ly != 0.0f) //スティックを入れた
	{
		float angle = atan2f(lx, ly);
		Camera* cam = FindGameObject<Camera>();
		VECTOR3 vel = cam->Forward() * AIR_CONTROL_ACCELERATION * MGetRotY(angle); //進むベクトル
		//VECTOR3 vel = VECTOR3(0, 0, 1) * acceleration * MGetRotY(angle); //進むベクトル

		velocity.x += vel.x * deltaTime;
		velocity.z += vel.z * deltaTime;

		VECTOR3 forward = VECTOR3(0, 0, 1) * MGetRotY(this->rotation.y); //今の、前ベクトル
		VECTOR3 velNorm = vel.Normalize();
		float c = velNorm.Dot(forward);
		if (c >= cos(30.0f * DegToRad))
		{
			//this->position += vel;
			this->rotation.y = atan2f(vel.x, vel.z);
		}
		else
		{
			VECTOR3 right = VECTOR3(1, 0, 0) * MGetRotY(this->rotation.y);
			float c = velNorm.Dot(right);
			if (c > 0)
			{
				this->rotation.y += 30.0f * DegToRad;
			}
			else
			{
				this->rotation.y -= 30.0f * DegToRad;
			}
		}
	}
	else
	{ //スティックを倒してない

	}

	velocity.y -= G * deltaTime;

	velocity.x = velocity.x * decay;
	velocity.z = velocity.z * decay;

	float t = 1.0f - powf(0.9f, deltaTime * 60.0f);
	rotation.x += (0.0f - rotation.x) * t;

	VECTOR3 nextPos = position + velocity * deltaTime;
	if (velocity.y < 0.0f)
	{
		//スイープ判定
		if (stage->CollideRay(position + VECTOR3(0, 120, 0), nextPos + VECTOR3(0, -0.1, 0), &hitPos)) {
			position = hitPos;
			velocity = VECTOR3(0.0f, 0.0f, 0.0f);
			rotation.x = 0.0f;
			moveState = MoveState::GROUND;
			return;
		}
	}

	if (pad->PushTrigger(Pad::RIDE))
	{
		moveState = MoveState::RIDING;
	}


}

void Broom::UpdateRiding(float deltaTime)
{
	// 地面との当たり判定
	Stage* stage = FindGameObject<Stage>();
	VECTOR3 hitPos;
	if (stage->CollideRay(position + VECTOR3(0, 120, 0), position + VECTOR3(0, -0.1, 0), &hitPos)) {
		position = hitPos;
	}

	Pad* pad = FindGameObject<Pad>();

	switch (flightState)
	{
	case FlightState::NORMAL:
		UpdateNormalFlight(deltaTime);
		break;

	case FlightState::BOOST:
		UpdateBoostFlight(deltaTime);
		break;
	}

	float maxSpeed = GetCurrentMaxSpeed();
	float speed = velocity.Size();
	float decelSpeed = 2000.0f;

	if (flightState == FlightState::NORMAL)
	{
		if (speed > maxSpeed)
		{
			speed = max(maxSpeed, speed - decelSpeed * deltaTime);
			VECTOR3 velocityNorm = velocity.Normalize();
			velocity = velocityNorm * speed;
		}
	}
	else if (flightState == FlightState::BOOST)
	{
		if (speed > maxSpeed)
		{
			VECTOR3 velocityNorm = velocity.Normalize();
			velocity = velocityNorm * maxSpeed;
		}
	}


	if (pad->PushTrigger(Pad::RIDE))
	{
		moveState = MoveState::FALLING;
		flightState = FlightState::NORMAL;
	}
}

void Broom::UpdateNormalFlight(float deltaTime)
{
	Pad* pad = FindGameObject<Pad>();
	float lx = pad->LStickX();
	float ly = pad->LStickY();

	float decay = powf(deceleration, deltaTime * 60.0f);
	float t = 1.0f - powf(0.9f, deltaTime * 60.0f);

	bool isOverSpeed = velocity.Size() > NORMALFLIGHT_MAX_SPEED;

	//通常飛行時にピッチ回転を正面に戻す
	rotation.x = rotation.x + (0.0f - rotation.x) * t;

	if (lx != 0.0f || ly != 0.0f) //スティックを入れた
	{
		float angle = atan2f(lx, ly);
		Camera* cam = FindGameObject<Camera>();
		VECTOR3 vel = cam->Forward() * acceleration * MGetRotY(angle); //進むベクトル
		//VECTOR3 vel = VECTOR3(0, 0, 1) * acceleration * MGetRotY(angle); //進むベクトル

		velocity += vel * deltaTime;

		VECTOR3 forward = VECTOR3(0, 0, 1) * MGetRotY(this->rotation.y); //今の、前ベクトル
		VECTOR3 velNorm = vel.Normalize();
		float c = velNorm.Dot(forward);
		if (c >= cos(30.0f * DegToRad))
		{
			//this->position += vel;
			this->rotation.y = atan2f(vel.x, vel.z);
		}
		else
		{
			VECTOR3 right = VECTOR3(1, 0, 0) * MGetRotY(this->rotation.y);
			float c = velNorm.Dot(right);
			if (c > 0)
			{
				this->rotation.y += 30.0f * DegToRad;
			}
			else
			{
				this->rotation.y -= 30.0f * DegToRad;
			}
		}
	}
	else
	{ //スティックを倒してない
		if (!isOverSpeed)
		{
			velocity.x = velocity.x * decay;
			velocity.z = velocity.z * decay;
		}
	}

	if (pad->Pushed(Pad::UP))
	{
		//velocity.y *= acceleration;
		velocity += VECTOR3(0, 1, 0) * acceleration * deltaTime;
	}
	else if (pad->Pushed(Pad::DOWN))
	{
		velocity += VECTOR3(0, -1, 0) * acceleration * deltaTime;
	}
	else
	{
		if (!isOverSpeed)
		{
			velocity.y = velocity.y * decay;
		}
	}

	/*VECTOR3 velocityNorm = velocity.Normalize();
	if (velocity.Size() > MAX_SPEED)
	{
		velocity = velocityNorm * MAX_SPEED;
	}*/

	if (velocity.Size() < MIN_SPEED && lx == 0.0f && ly == 0.0f && !pad->Pushed(Pad::UP) && !pad->Pushed(Pad::DOWN))
	{
		velocity = VECTOR3(0, 0, 0);
	}

	if (pad->Pushed(Pad::BOOST))
	{
		flightState = FlightState::BOOST;
		//currentMaxSpeed = GetCurrentMaxSpeed();
	}
}

void Broom::UpdateBoostFlight(float deltaTime)
{
	Pad* pad = FindGameObject<Pad>();
	float lx = pad->LStickX();
	float ly = pad->LStickY();
	float rx = pad->RStickX();
	float ry = pad->RStickY();

	float turnSpeed = 50.0f;

	if (pad->Pushed(Pad::BOOST))
	{
		if (lx != 0)
		{
			rotation.y += lx * (turnSpeed * DegToRad) * deltaTime;
		}

		if (ly != 0)
		{
			rotation.x += ly * (turnSpeed * DegToRad) * deltaTime;
		}
		//ピッチ回転の最大角度と最小角度の制限
		rotation.x = std::clamp(rotation.x, (-80.0f * DegToRad), (80.0f * DegToRad));

		/*VECTOR3 forward = Forward();*/
		float speed = velocity.Size() + (acceleration * deltaTime);
		velocity = Forward() * speed;

		/*VECTOR3 vel = Forward() * acceleration;
		velocity += vel * deltaTime;*/
	}
	else
	{
		flightState = FlightState::NORMAL;
		//currentMaxSpeed = GetCurrentMaxSpeed();
	}
}

void Broom::UpdateDead(float deltaTime)
{
	if (moveState == MoveState::GROUND)
		return;

	Stage* stage = FindGameObject<Stage>();
	VECTOR3 hitPos;

	//float decay = powf(0.999f, deltaTime * 60.0f);

	velocity.y -= G * deltaTime;

	/*velocity.x = velocity.x * decay;
	velocity.z = velocity.z * decay;*/

	float t = 1.0f - powf(0.9f, deltaTime * 60.0f);
	rotation.x += (0.0f - rotation.x) * t;

	VECTOR3 nextPos = position + velocity * deltaTime;
	if (velocity.y < 0.0f)
	{
		//スイープ判定
		if (stage->CollideRay(position + VECTOR3(0, 120, 0), nextPos + VECTOR3(0, -0.1, 0), &hitPos)) {
			position = hitPos;
			velocity = VECTOR3(0.0f, 0.0f, 0.0f);
			rotation.x = 0.0f;
			moveState = MoveState::GROUND;
			return;
		}
	}

	position += velocity * deltaTime;
}

float Broom::GetCurrentMaxSpeed()
{
	switch (flightState)
	{
	case FlightState::NORMAL:
		return NORMALFLIGHT_MAX_SPEED;
		break;
		
	case FlightState::BOOST:
		return BOOSTFLIGHT_MAX_SPEED;
		break;

	default:
		return 0;
		break;
	}
	
}

bool Broom::isBoosted()
{
	if (flightState == FlightState::BOOST)
		return true;

	return false;
}

VECTOR3 Broom::GetRotation()
{
	return rotation;
}

VECTOR3 Broom::Forward()
{
	return VECTOR3(0, 0, 1) * MGetRotX(rotation.x) * MGetRotY(rotation.y);
}

bool Broom::CheckHitEnemyBullet(VECTOR3 bPos, float radius)
{
	VECTOR3 center = position + hitSphereP->position;
	float dist = (center.x - bPos.x) * (center.x - bPos.x) + 
			     (center.y - bPos.y) * (center.y - bPos.y) + 
		         (center.z - bPos.z) * (center.z - bPos.z);

	float addRad = (radius + hitSphereP->radius) * (radius + hitSphereP->radius);

	ImGui::Begin("bullet");
	ImGui::Text("dist: %.2f", dist);
	ImGui::End();

	if (dist < addRad)
	{
		return true;
	}

	return false;
}

void Broom::OnDamage(float dmg)
{
	if (!isAlive)
		return;

	health -= dmg;

	if (health <= 0.0f)
		Dead();
}

void Broom::Dead()
{
	health = 0.0f;
	isAlive = false;
	velocity = VECTOR3(0, 0, 0);
	lockOnTarget = nullptr;
	flightState = FlightState::NORMAL;
}

bool Broom::IsDeathAnimationFinished()
{
	if (!isAlive && moveState == MoveState::GROUND)
		return true;

	return false;
}

float Broom::GetMaxHealth()
{
	return MAX_HEALTH;
}

float Broom::GetMaxMP()
{
	return MAX_MP;
}

void Broom::UpdateAttackState(float deltaTime)
{
	MagicActionRestriction currentMagicCastingRestriction = magics_[currentMagicIndex]->GetCastingRestriction();
	MagicActionRestriction currentMagicRecoveryRestriction = magics_[currentMagicIndex]->GetRecoveryRestriction();

	switch (attackState_)
	{
	case AttackState::IDLE:

		break;

	case AttackState::CASTING:
		velocity = currentMagicCastingRestriction.accelerationRate * deltaTime


		break;

	case AttackState::ACTIVE:

		break;

	case AttackState::RECOVERY:

		break;

	}
}

void Broom::UpdateMP(float deltaTime)
{
	if (mpRegenDelayTimer > 0.0f)
	{
		mpRegenDelayTimer -= deltaTime;

		if (mpRegenDelayTimer <= 0.0f)
			mpRegenDelayTimer = 0.0f;
	}
	else
	{
		if (mp < MAX_MP)
		{
			mp += MP_REGEN_SPEED * deltaTime;

			if (mp >= MAX_MP)
				mp = MAX_MP;
		}
	}
}

void Broom::UpdateAttack(float deltaTime)
{
	for (MagicBase* magic : magics_)
	{
		magic->UpdateCooldown(deltaTime);
	}

	if (magics_.empty() || currentMagicIndex < 0 || currentMagicIndex >= magics_.size())
	{
		return;
	}

	MagicBase* currentMagic = magics_[currentMagicIndex];

	if (currentMagic == nullptr)
		return;

	Pad* pad = FindGameObject<Pad>();

	if (pad->PushTrigger(Pad::ATTACK))
	{
		if (mp >= currentMagic->GetMPCost() && currentMagic->IsReady())
		{
			currentMagic->Cast(*this);
			mp -= currentMagic->GetMPCost();
			mpRegenDelayTimer = MP_REGEN_DELAY;
			currentMagic->StartCooldown();
		}
	}
}

void Broom::UpdateMagicSelection()
{
	currentMagicIndex++;
	if (currentMagicIndex >= magics_.size())
		currentMagicIndex = 0;
}

