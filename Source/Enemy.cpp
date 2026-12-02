#include "Enemy.h"
#include <assert.h>
#include "../ImGui/imgui.h"
#include "Broom.h"
#include "EnemyBullet.h"

namespace
{
    const float MOVE_SPEED = 1000.0f;
    const float MIN_DISTANCE = 1500.0f;
    const float MAX_DISTANCE = 3000.0f;
    const float SEARCH_RANGE = 5000.0f;
}

Enemy::Enemy(VECTOR3 pos, float rotY)
{
	hModel = MV1LoadModel("data/models/Character/Enemy/EnemyDark.mv1");
	assert(hModel > 0);
	int root = MV1SearchFrame(hModel, "root");
	MV1SetFrameUserLocalMatrix(hModel, root, MGetRotY(DX_PI_F));
	position = pos;
	spawnPoint = pos;
	rotation = VECTOR3(0, rotY, 0);

    scale *= 30;

	capsule = new CapsuleE(VECTOR3(0, 120, 0), VECTOR3(0, 0, 0), 50);
	health = 3.0f;

    attackState = AttackState::WAIT;
    stateTimer = 0.0f;

    moveState = MoveState::STOP;

    isAlive = true;
}

Enemy::~Enemy()
{
	delete capsule;
}

void Enemy::Update()
{
    float deltaTime = Time::DeltaTime();

    UpdateMovement(deltaTime);

    switch (attackState)
    {
    case AttackState::WAIT:
        UpdateWait(deltaTime);
        break;

    case AttackState::WINDUP:
        UpdateWindup(deltaTime);
        break;

    case AttackState::ATTACKING:
        UpdateAttacking(deltaTime);
        break;

    case AttackState::RECOVERY:
        UpdateRecovery(deltaTime);
        break;
    }

    ImGui::Begin("EnemyHealth");
    ImGui::Text("HP: %f", health);
    ImGui::End();
}

void Enemy::Draw()
{
	Object3D::Draw();
	// カプセルを表示

	int wp = MV1SearchFrame(hModel, "wp");
	//MATRIX m = MV1GetFrameLocalWorldMatrix(hModel, wp);

    VECTOR3 p1 = capsule->bottom + position - VECTOR3(0, 50, 0);
    VECTOR3 p2 = capsule->top + position - VECTOR3(0, 50, 0);

	//DrawCapsule3D(p1, p2, capsule->radius, 10, COL_RED, COL_RED, FALSE);
}

bool Enemy::CheckBulletHitCharacter(VECTOR3 bPos, float bRad)
{
    // 1. キャラクターの足元(pos)からカプセルの線分（両端の球の中心 P1, P2）を作る
    // 半径分だけ上下を内側にずらすのがポイント
  /*  VECTOR3 p1 = VAdd(position, VGet(0.0f, capsule->radius, 0.0f));
    VECTOR p2 = VAdd(position, VGet(0.0f, VSize(capsule->top - capsule->bottom) - capsule->radius, 0.0f));*/
    VECTOR3 p1 = capsule->bottom + position - VECTOR3(0, 50, 0);
    VECTOR3 p2 = capsule->top + position - VECTOR3(0, 50, 0);

    // 身長が半径*2より小さい場合の安全対策
    if (p2.y < p1.y) p2.y = p1.y;

    // 2. 線分 P1-P2 上で、弾の中心(bullet.pos)に最も近い点 Q を求める
    VECTOR v = VSub(p2, p1);
    VECTOR w = VSub(bPos, p1);

    float c1 = VDot(w, v);
    float c2 = VDot(v, v);
    VECTOR q; // 最近傍点

    if (c1 <= 0.0f)
    {
        q = p1;
    }
    else if (c2 <= c1)
    {
        q = p2;
    }
    else
    {
        float b = c1 / c2;
        q = VAdd(p1, VScale(v, b));
    }

    // 3. 距離の2乗で判定（ルート計算を省いて高速化）
    VECTOR diff = VSub(bPos, q);
    float distSq = VDot(diff, diff);
    float rSum = capsule->radius + bRad;

    if (distSq <= rSum * rSum)
    {
        // 当たった場合、キャラクター表面のヒット座標を算出
        //if (outHitPos != nullptr)
        //{
        //    VECTOR dir = VNorm(diff); // Qから弾への方向
        //    *outHitPos = VAdd(q, VScale(dir, capsule->radius));
        //}
        return true;
    }

    return false;
}

void Enemy::OnDamage(float dmg)
{
    health -= dmg;

    if (health <= 0.0f)
    {
        Dead();
        DestroyMe();
    }
}

void Enemy::UpdateWait(float deltaTime)
{
    stateTimer += deltaTime;
    if (stateTimer >= 5.0f)
    {
        stateTimer = 0.0f;
        attackState = AttackState::WINDUP;
        return;
    }

    UpdateAimToPlayer(deltaTime);

    //Broom* b = FindGameObject<Broom>();
    //VECTOR3 toBroom = b->GetPosition() - position;  //自分(ゴブリン)からプレイヤーのベクトル

    ////position += Forward() * 3.0f;
    ////右にいれば、角度を増やす

    //VECTOR3 right = VECTOR3(-1, 0, 0) * MGetRotY(rotation.y);
    //VECTOR3 up = VECTOR3(0, 1, 0) * MGetRotX(rotation.x) * MGetRotY(rotation.y);
    //VECTOR3 bNorm = toBroom.Normalize();

    //float ip = right.Dot(bNorm);
    //float iq = up.Dot(bNorm);

    //if (ip > 0)
    //{
    //    rotation.y += 1.0f * DegToRad;
    //}
    ////左にいれば、角度を減らす
    //else if (ip < 0)
    //{
    //    rotation.y -= 1.0f * DegToRad;
    //}

    //if (iq > 0)
    //{
    //    rotation.x += 1.0f * DegToRad;
    //}
    //else if (iq < 0)
    //{
    //    rotation.x -= 1.0f * DegToRad;
    //}

    //VECTOR3 f = spawnPoint - position;
    //if (f.Size() > 1000.0f) //行動範囲(テリトリー)の外
    //{
    //    state = sGoBack;
    //}
}

void Enemy::UpdateWindup(float deltaTime)
{
    stateTimer += deltaTime;
    if (stateTimer >= 1.0f)
    {
        stateTimer = 0.0f;
        attackState = AttackState::ATTACKING;
        return;
    }

    if (stateTimer <= 0.7f)
    {
        UpdateAimToPlayer(deltaTime);
    }
}

void Enemy::UpdateAttacking(float deltaTime)
{
    new EnemyBullet(VECTOR3(position.x, position.y + 100, position.z), rotation, VECTOR3(0, 0, -3000), 10, 5);

    attackState = AttackState::RECOVERY;
}

void Enemy::UpdateRecovery(float deltaTime)
{
    stateTimer += deltaTime;
    if (stateTimer >= 1.0f)
    {
        stateTimer = 0.0f;
        attackState = AttackState::WAIT;
        return;
    }
}

void Enemy::UpdateAimToPlayer(float deltaTime)
{
    Broom* b = FindGameObject<Broom>();

    if (b == nullptr)
    {
        return;
    }

    VECTOR3 toBroom = b->GetPosition() - position;  //自分(ゴブリン)からプレイヤーのベクトル

    //position += Forward() * 3.0f;
    //右にいれば、角度を増やす

    VECTOR3 right = VECTOR3(-1, 0, 0) * MGetRotY(rotation.y);
    VECTOR3 up = VECTOR3(0, 1, 0) * MGetRotX(rotation.x) * MGetRotY(rotation.y);
    VECTOR3 bNorm = toBroom.Normalize();

    float ip = right.Dot(bNorm);
    float iq = up.Dot(bNorm);

    const float turnSpeed = 60.0f * DegToRad;

    if (ip > 0)
    {
        rotation.y += turnSpeed * deltaTime;
    }
    //左にいれば、角度を減らす
    else if (ip < 0)
    {
        rotation.y -= turnSpeed * deltaTime;
    }

    if (iq > 0)
    {
        rotation.x += turnSpeed * deltaTime;
    }
    else if (iq < 0)
    {
        rotation.x -= turnSpeed * deltaTime;
    }
}

void Enemy::UpdateMovement(float deltaTime)
{
    Broom* broom = FindGameObject<Broom>();

    if (broom == nullptr)
    {
        moveState = MoveState::STOP;
        velocity = VECTOR3(0, 0, 0);
        return;
    }

    VECTOR3 toPlayer = broom->GetPosition() - position;
    float distance = toPlayer.Size();


    if (distance > SEARCH_RANGE)
    {
        moveState = MoveState::STOP;
        velocity = VECTOR3(0.0f, 0.0f, 0.0f);
        return;
    }

    switch (moveState)
    {
    case MoveState::APPROACH:
        toPlayer = toPlayer.Normalize();
        velocity = toPlayer * MOVE_SPEED;

        if (distance < MAX_DISTANCE)
        {
            moveState = MoveState::STRAFE;
            return;
        }

   
        break;

    case MoveState::RETREAT:
        toPlayer = toPlayer.Normalize();
        velocity = -toPlayer * MOVE_SPEED;

        if (distance > MIN_DISTANCE)
        {
            moveState = MoveState::STRAFE;
            return;
        }
        break;

    case MoveState::STRAFE:
        
        velocity = VECTOR3(0.0f, 0.0f, 0.0f);

        if (distance > MAX_DISTANCE)
        {
            moveState = MoveState::APPROACH;
            return;
        }

        if (distance < MIN_DISTANCE)
        {
            moveState = MoveState::RETREAT;
            return;
        }
        break;

    case MoveState::STOP:
        if (distance < SEARCH_RANGE)
        {
            moveState = MoveState::APPROACH;
            return;
        }
        break;
    }

    position += velocity * deltaTime;
}

//// カプセル（キャラクター）と球（弾）の当たり判定
//// outHitPos : 当たった場所の座標を受け取る変数
//bool CheckBulletHitCharacter(const MagicBullet& bullet, VECTOR* outHitPos = nullptr) 
//{
//    // 1. キャラクターの足元(pos)からカプセルの線分（両端の球の中心 P1, P2）を作る
//    // 半径分だけ上下を内側にずらすのがポイント
//    VECTOR3 p1 = VAdd(position, VGet(0.0f, capsule->radius, 0.0f));
//    VECTOR p2 = VAdd(chara.pos, VGet(0.0f, chara.height - chara.radius, 0.0f));
//
//    // 身長が半径*2より小さい場合の安全対策
//    if (p2.y < p1.y) p2.y = p1.y;
//
//    // 2. 線分 P1-P2 上で、弾の中心(bullet.pos)に最も近い点 Q を求める
//    VECTOR v = VSub(p2, p1);
//    VECTOR w = VSub(bullet.pos, p1);
//
//    float c1 = VDot(w, v);
//    float c2 = VDot(v, v);
//    VECTOR q; // 最近傍点
//
//    if (c1 <= 0.0f) 
//    {
//        q = p1;
//    }
//    else if (c2 <= c1) 
//    {
//        q = p2;
//    }
//    else 
//    {
//        float b = c1 / c2;
//        q = VAdd(p1, VScale(v, b));
//    }
//
//    // 3. 距離の2乗で判定（ルート計算を省いて高速化）
//    VECTOR diff = VSub(bullet.pos, q);
//    float distSq = VDot(diff, diff);
//    float rSum = chara.radius + bullet.radius;
//
//    if (distSq <= rSum * rSum) 
//    {
//        // 当たった場合、キャラクター表面のヒット座標を算出
//        if (outHitPos != nullptr) 
//        {
//            VECTOR dir = VNorm(diff); // Qから弾への方向
//            *outHitPos = VAdd(q, VScale(dir, chara.radius));
//        }
//        return true;
//    }
//
//    return false;
//}
//
