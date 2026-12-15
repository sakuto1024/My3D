#pragma once
#include "MagicBase.h"

class MultiMagic : public MagicBase
{
public:
	MultiMagic();
	~MultiMagic();

	void Cast(Broom& caster) override;

private:

};
