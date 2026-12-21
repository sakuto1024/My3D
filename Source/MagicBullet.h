#pragma once
#include "Object3D.h"

class Enemy;

/// <summary>
/// 魔法弾の速度,
/// 魔法弾の半径,
/// 魔法弾の生存時間,
/// 魔法弾の攻撃力,
/// 魔法弾の最大旋回角速度（度/秒）
/// </summary>
struct MagicBulletParam
{
	float speed;			// 魔法弾の速度
	float radius;			// 魔法弾の半径
	float lifeTime;			// 魔法弾の生存時間
	float damage;			// 魔法弾の攻撃力
	float homingTurnSpeed;	// 魔法弾の最大旋回角速度（度/秒）
};

class MagicBullet : public Object3D
{
public:
	MagicBullet(VECTOR3 pos, VECTOR3 dir, const MagicBulletParam& param, Enemy* tgt);;
	~MagicBullet();

	void Update() override;
	void Draw() override;

	VECTOR3 GetDirection() { return direction; }	// 魔法弾の進行方向を取得する

private:
	void UpdateHoming(float deltaTime);

	VECTOR3 velocity;
	float lifeTime;

	VECTOR3 direction;
	MagicBulletParam parameter;
	Enemy* target;


};
