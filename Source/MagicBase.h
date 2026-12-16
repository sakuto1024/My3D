#pragma once

class Broom;

class MagicBase
{
public:
	MagicBase(float mpCost, float cooldown, float castTime, float recoveryTime);
	virtual ~MagicBase() = default;

	virtual void Cast(Broom& caster) = 0;

	//メンバ変数を変更する必要がないためconstを付ける
	float GetMPCost() const { return mpCost_; }
	float GetCooldown() const { return cooldown_; }
	float GetCastTime() const{ return castTime_; }
	float GetRecoveryTime() const { return recoveryTime_; }

	void UpdateCooldown(float deltaTime);
	void StartCooldown();
	bool IsReady() const;

protected:
	float mpCost_;
	float cooldown_;
	float cooldownTimer_;
	float castTime_;
	float recoveryTime_;
};
