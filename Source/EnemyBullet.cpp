#include "EnemyBullet.h"
#include "Broom.h"
#include <assert.h>


EnemyBullet::EnemyBullet(VECTOR3 pos, VECTOR3 rot, VECTOR3 vel, float r, float lt)
{
	position = pos;
	speed = vel;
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

	velocity = speed * MGetRotX(rotation.x) * MGetRotY(rotation.y);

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
		broom->OnDamage(50.0f);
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
	DrawSphere3D(position, radius, 10, GetColor(0, 255, 255), GetColor(0, 255, 255), TRUE);
}
