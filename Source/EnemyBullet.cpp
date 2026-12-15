#include "EnemyBullet.h"
#include "Broom.h"
#include <assert.h>
#include <algorithm>

namespace
{
	const float HOMING_TURN_SPEED = 90.0f;

	const float NORMAL_MAGIC_DAMAGE = 15.0f;
}

EnemyBullet::EnemyBullet(VECTOR3 pos, VECTOR3 rot, VECTOR3 vel, float r, float lt)
{
	position = pos;
	speed = vel.Size();
	direction = vel * MGetRotX(rot.x) * MGetRotY(rot.y);
	direction = direction.Normalize();
	rotation = rot;
	radius = r;
	lifeTime = lt;
}

EnemyBullet::~EnemyBullet()
{
}

void EnemyBullet::Update()
{
	float dt = Time::DeltaTime();

	UpdateHoming(dt);

	velocity = direction * speed;

	position += velocity * dt;

	lifeTime -= dt;

	if (lifeTime <= 0.0f)
	{
		DestroyMe();
		return;
	}

	Broom* broom = FindGameObject<Broom>();
	if (broom == nullptr)
	{
		return;
	}

	if (broom->CheckHitEnemyBullet(position, radius))
	{
		broom->OnDamage(NORMAL_MAGIC_DAMAGE);
		DestroyMe();
		return;
	}

	//auto enemies = FindGameObjects<Enemy>();
	//for (auto e : enemies)
	//{
	//	if (e->CheckBulletHitCharacter(position, radius))
	//	{
	//		e->OnDamage(1.5f);
	//		DestroyMe();
	//		return;  //for文から抜ける
	//	}
	//}
}

void EnemyBullet::Draw()
{
	DrawSphere3D(position, radius, 10, GetColor(255, 0, 0), GetColor(0, 255, 255), TRUE);
}

void EnemyBullet::UpdateHoming(float deltaTime)
{
	Broom* broom = FindGameObject<Broom>();

	if (broom == nullptr || !broom->IsAlive())
		return;

	VECTOR3 targetDir = (broom->GetPosition() + VECTOR3(0, 120, 0)) - position;
	if (targetDir.Size() < 0.0001f)
		return;
	targetDir = targetDir.Normalize();

	//float dotProduct = direction.Dot(targetDir);
	float dotProduct = VDot(direction, targetDir);
	dotProduct = std::clamp(dotProduct, -1.0f, 1.0f);
	float angle = acosf(dotProduct);	//内積から角度を算出
	float maxAngle = HOMING_TURN_SPEED * DegToRad * deltaTime;

	//VECTOR3 crossProduct = direction.Cross(targetDir);
	VECTOR3 crossProduct = VCross(direction, targetDir);


	if (angle <= maxAngle)
	{
		direction = targetDir;
		return;
	}
	else
	{
		if (crossProduct.Size() < 0.0001f)
		{
			VECTOR3 reference = VECTOR3(0, 1, 0);

			if (fabsf(direction.y) > 0.9f)
			{
				reference = VECTOR3(1, 0, 0);
			}

			crossProduct = VCross(direction, reference);
		}

		VECTOR3 axis = crossProduct.Normalize();

		// 回転前の角度
		float beforeAngle = angle;

		MATRIX mat = MGetRotAxis(axis, maxAngle);

		direction = VTransformSR(direction, mat);
		direction = direction.Normalize();

		/*	direction = direction * MGetRotAxis(axis, maxAngle);
			direction = direction.Normalize();*/

			// 回転後の角度
		float afterDot = direction.Dot(targetDir);
		//float afterDot = VDot(direction, targetDir);
		afterDot = std::clamp(afterDot, -1.0f, 1.0f);
		float afterAngle = acosf(afterDot);
	}
}
