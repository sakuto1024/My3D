#include "MagicBase.h"

MagicBase::MagicBase(float mpCost, float cooldown, float castTime, float recoveryTime)
	:mpCost_(mpCost),
	cooldown_(cooldown),
	castTime_(castTime),
	recoveryTime_(recoveryTime)
{
}
