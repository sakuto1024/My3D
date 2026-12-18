#include "MultiMagic.h"
#include "MagicBullet.h"
#include "Broom.h"

namespace
{
	const float MAGIC_MP_COST = 15.0f;
	const float MAGIC_COOLDOWN = 3.0f;

	const MagicBulletParam MULTI_MAGIC
	{
		1800.0f,	//速度
		20.0f,		//半径
		10.0f,		//生存時間
		1.5f,		//攻撃力
		60.0f		//最大旋回速度
	};

	const MagicActionRestriction castingRestriction
	{
		0.8f,
		0.8f,
		0.8f,
		true,
		true,
		true,
		false
	};

	const MagicActionRestriction recoveryRestriction
	{
		0.8f,
		0.8f,
		0.8f,
		true,
		true,
		true,
		false
	};
}

MultiMagic::MultiMagic()
	:MagicBase(MAGIC_MP_COST, MAGIC_COOLDOWN, 0.0f, 0.0f, castingRestriction, recoveryRestriction)
{
}

MultiMagic::~MultiMagic()
{
}

void MultiMagic::Cast(Broom& caster)
{
	VECTOR3 pPos = caster.GetPosition();

	for (int i = -1; i < 2; i++)
	{
		new MagicBullet(VECTOR3(pPos.x, pPos.y + 100.0f, pPos.z), caster.Forward() * MGetRotY(30.0f * i * DegToRad), MULTI_MAGIC, caster.GetLockOnTarget());
	}
}
	
