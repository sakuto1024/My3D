#include "NormalMagic.h"
#include "MagicBullet.h"
#include "Broom.h"

namespace
{
	const float MAGIC_MP_COST = 10.0f;
	const float MAGIC_COOLDOWN = 0.3f;

	const MagicBulletParam NORMAL_MAGIC
	{
		3000.0f,	//速度
		20.0f,		//半径
		5.0f,		//生存時間
		1.5f,		//攻撃力
		60.0f		//最大旋回速度
	};

	const MagicActionRestriction castingRestriction
	{
		1.0f,
		1.0f,
		1.0f,
		true,
		true,
		true,
		false
	};

	const MagicActionRestriction recoveryRestriction
	{
		1.0f,
		1.0f,
		1.0f,
		true,
		true,
		true,
		false
	};
}

NormalMagic::NormalMagic()
	:MagicBase(MAGIC_MP_COST, MAGIC_COOLDOWN, 0.0f, 0.0f, castingRestriction, recoveryRestriction)
{
}

NormalMagic::~NormalMagic()
{
}

void NormalMagic::Cast(Broom& caster)
{
	VECTOR3 pPos = caster.GetPosition();

	new MagicBullet(VECTOR3(pPos.x, pPos.y + 100.0f, pPos.z), caster.Forward(), NORMAL_MAGIC, caster.GetLockOnTarget());
}
