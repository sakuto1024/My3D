#include "MagicBullet.h"
#include "Enemy.h"
#include <assert.h>


MagicBullet::MagicBullet(VECTOR3 pos, VECTOR3 rot, VECTOR3 vel, float r, float lt)
{
	position = pos;
	speed = vel;
	rotation = rot;
	radius = r;
	lifeTime = lt;
}

MagicBullet::~MagicBullet()
{
}

void MagicBullet::Update()
{
	float dt = Time::DeltaTime();

	velocity = speed * MGetRotX(rotation.x) * MGetRotY(rotation.y);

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
		if (e->CheckBulletHitCharacter(position, radius))
		{
			e->OnDamage(1.5f);
			DestroyMe();
			return;  //for文から抜ける
		}
	}
}

void MagicBullet::Draw()
{
	DrawSphere3D(position, radius, 10, GetColor(0, 255, 255), GetColor(0, 255, 255), TRUE);
}
