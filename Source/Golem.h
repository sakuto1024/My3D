#pragma once
#include "Object3D.h"
#include "Animator.h"

class CapsuleG {
public:
	VECTOR3 top;
	VECTOR3 bottom;
	float radius;
	CapsuleG(VECTOR3 p1, VECTOR3 p2, float rad) {
		top = p1;
		bottom = p2;
		radius = rad;
	}
};

/// <summary>
/// 
/// </summary>
class Golem : public Object3D
{
public:
	/// <summary>
	/// コンストラクター
	/// </summary>
	/// <param name="pos">初期座標</param>
	/// <param name="rotY">向き(ラジアン)</param>
	Golem(VECTOR3 pos, float rotY);
	~Golem();
	void Update() override;
	void Draw() override;

	/// <summary>
	/// プレイヤーからの攻撃を受ける
	/// </summary>
	/// <param name="pos1">線分の点1</param>
	/// <param name="pos2">線分の点2</param>
	/// <returns>当たってたらtrueを返す</returns>
	bool PlayerAttack(VECTOR3 pos1, VECTOR3 pos2);
private:
	Animator* animator;
	CapsuleG* capsule;
	VECTOR3 spawnPoint;

	enum State {
		sNormal, //通常状態
		sChase,  //プレイヤーを追う
		sGoBack, //帰る
		sDamage, //ダメージ
	};

	State state;
	void UpdateNormal();
	void UpdateChase();
	void UpdateGoBack();
	void UpdateDamage();


	enum AnimID {
		aStand,
		aRun,
		aDamage
	};
};



