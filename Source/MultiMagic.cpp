#include "MultiMagic.h"
#include "MagicBullet.h"
#include "Broom.h"

namespace
{
	const float MAGIC_MP_COST = 15.0f;
	const float MAGIC_COOLDOWN = 3.0f;

	const float MAGIC_CAST_TIME = 1.0f;
	const float MAGIC_RECOVERY_TIME = 0.5f;

	const std::string MAGIC_NAME = "MultiMagic";

	const MagicBulletParam MULTI_MAGIC
	{
		1800.0f,	//速度
		20.0f,		//半径
		10.0f,		//生存時間
		1.5f,		//攻撃力
		60.0f		//最大旋回速度
	};

	const MagicActionRestriction CASTING_RESTRICTION
	{
		0.5f,
		0.5f,
		0.8f,
		true,
		true,
		true,
		true
	};

	const MagicActionRestriction RECOVERY_RESTRICTION
	{
		0.5f,
		0.7f,
		0.7f,
		true,
		false,
		true,
		false
	};
}

MultiMagic::MultiMagic()
	:MagicBase(MAGIC_MP_COST, MAGIC_COOLDOWN, MAGIC_CAST_TIME, MAGIC_RECOVERY_TIME, CASTING_RESTRICTION, RECOVERY_RESTRICTION, MAGIC_NAME)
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
	
