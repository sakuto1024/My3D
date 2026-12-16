#include "MagicBase.h"

MagicBase::MagicBase(float mpCost, float cooldown, float castTime, float recoveryTime)
	:mpCost_(mpCost),
	cooldown_(cooldown),
	cooldownTimer_(0.0f),
	castTime_(castTime),
	recoveryTime_(recoveryTime)
{
}

void MagicBase::UpdateCooldown(float deltaTime)
{
	if (cooldownTimer_ > 0.0f)
	{
		cooldownTimer_ -= deltaTime;

		if (cooldownTimer_ <= 0.0f)
			cooldownTimer_ = 0.0f;
	}
}

void MagicBase::StartCooldown()
{
	cooldownTimer_ = cooldown_;
}

bool MagicBase::IsReady() const
{
	return cooldownTimer_ <= 0.0f;
}
