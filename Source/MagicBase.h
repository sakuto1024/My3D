#pragma once
#include <string>

class Broom;

/// <summary>
/// 最大移動速度倍率,
/// 加速度倍率,
/// 旋回速度倍率,
/// 移動操作の許可,
/// 旋回操作の許可,
/// ブースト飛行の許可,
/// 魔法キャンセルの許可
/// </summary>
struct MagicActionRestriction
{
	float moveSpeedRate = 1.0f;		//最大移動速度倍率
	float accelerationRate = 1.0f;	//加速度倍率
	float turnSpeedRate = 1.0f;		//旋回速度倍率
	bool canMove = true;			//移動操作の許可
	bool canTurn = true;			//旋回操作の許可
	bool canBoost = true;			//ブースト飛行の許可
	bool canCancel = true;			//魔法キャンセルの許可
};

class MagicBase
{
public:
	MagicBase(float mpCost, float cooldown, float castTime, float recoveryTime,
		const MagicActionRestriction& castingRestriction, const MagicActionRestriction& recoveryRestriction, const std::string& name);
	virtual ~MagicBase() = default;

	virtual void Cast(Broom& caster) = 0;
	
	//メンバ変数を変更する必要がないためconstを付ける
	float GetMPCost() const { return mpCost_; }
	float GetCooldown() const { return cooldown_; }
	float GetCooldownTimer() const { return cooldownTimer_; }
	float GetCastTime() const{ return castTime_; }
	float GetRecoveryTime() const { return recoveryTime_; }

	void UpdateCooldown(float deltaTime);
	void StartCooldown();
	bool IsReady() const;

	MagicActionRestriction GetCastingRestriction() const { return castingRestriction_; }
	MagicActionRestriction GetRecoveryRestriction() const { return recoveryRestriction_; }

	const std::string GetName() const { return name_; }

protected:
	float mpCost_;
	float cooldown_;
	float cooldownTimer_;
	float castTime_;
	float recoveryTime_;

	MagicActionRestriction castingRestriction_;
	MagicActionRestriction recoveryRestriction_;

	std::string name_;
};
