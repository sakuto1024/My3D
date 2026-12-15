#pragma once
#include "MagicBase.h"

class NormalMagic : public MagicBase
{
public:
	NormalMagic();
	~NormalMagic();

	void Cast(Broom& caster) override;

private:

};
