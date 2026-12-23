#include "MagicBullet.h"
#include "Enemy.h"
#include <assert.h>
#include <algorithm>
#include "../ImGui/imgui.h"

#define DEBUG_MODE false

MagicBullet::MagicBullet(VECTOR3 pos, VECTOR3 dir, const MagicBulletParam& param, Enemy* tgt)
{
	position = pos;
	direction = dir.Normalize();
	parameter = param;
	target = tgt;
	lifeTime = param.lifeTime;
}

MagicBullet::~MagicBullet()
{
}

void MagicBullet::Update()
{
	float dt = Time::DeltaTime();

	UpdateHoming(dt);

	velocity = direction * parameter.speed;

	position += velocity * dt;

	lifeTime -= dt;

	if (lifeTime <= 0.0f)
	{
		DestroyMe();
		return;
	}

	auto enemies = FindGameObjects<Enemy>();
	for (auto e : enemies)
	{
		if (e->CheckBulletHitCharacter(position, parameter.radius))
		{
			e->OnDamage(parameter.damage);
			DestroyMe();
			return;  //for文から抜ける
		}
	}
}

void MagicBullet::Draw()
{
	DrawSphere3D(position, parameter.radius, 10, GetColor(0, 255, 255), GetColor(0, 255, 255), TRUE);
}

void MagicBullet::UpdateHoming(float deltaTime)
{
	if (target == nullptr || parameter.homingTurnSpeed == 0.0f)
		return;

	auto enemies = FindGameObjects<Enemy>();
	bool found = false;

	for (Enemy* en : enemies)
	{
		if (target == en && en->IsAlive())
		{
			found = true;
			break;
		}
	}

	if (!found)
	{
		target = nullptr;
		return;
	}

	VECTOR3 targetDir = target->GetPosition() - position;
	if (targetDir.Size() < 0.0001f)
		return;
	targetDir= targetDir.Normalize();

	//float dotProduct = direction.Dot(targetDir);
	float dotProduct = VDot(direction, targetDir);
	dotProduct = std::clamp(dotProduct, -1.0f, 1.0f);
	float angle = acosf(dotProduct);	//内積から角度を算出
	float maxAngle = parameter.homingTurnSpeed * DegToRad * deltaTime;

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

			crossProduct = direction.Cross(reference);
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

#if DEBUG_MODE
		ImGui::Begin("HomingDebug");
		ImGui::Text("Before: %.3f", beforeAngle / DegToRad);
		ImGui::Text("After : %.3f", afterAngle / DegToRad);
		ImGui::Text("Max   : %.3f", maxAngle / DegToRad);
		ImGui::End();
#endif
		
	}

	



}
