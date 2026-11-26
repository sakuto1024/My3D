#include "MagicBullet.h"
#include "Enemy.h"
#include <assert.h>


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

	VECTOR3 targetDir = target->GetPosition() - position;
	float dotProduct = direction.Dot(targetDir.Normalize());
	float angle = acosf(dotProduct);
	float maxAngle = parameter.homingTurnSpeed * DegToRad * deltaTime;
	VECTOR3 crossProduct = direction.Cross(targetDir.Normalize());

	if (angle > maxAngle)
	{
		angle = maxAngle;
	}

	



}
