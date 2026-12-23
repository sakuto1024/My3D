#include "Enemy.h"
#include <assert.h>
#include "../ImGui/imgui.h"
#include "Broom.h"
#include "EnemyBullet.h"
#include "Stage.h"
#include "MagicBullet.h"

#define DEBUG_MODE false

namespace
{
    const float MOVE_SPEED = 1000.0f;
    const float STRAFE_SPEED = 1000.0f;

    const float WAIT_STATE_DURATION = 3.0f;
    const float WINDUP_STATE_DURATION = 1.0f;
    const float AIM_DURATION = 0.7f;
    const float RECOVERY_STATE_DURATION = 1.0f;

    const float APPROACH_START_DISTANCE = 3500.0f;
    const float APPROACH_END_DISTANCE = 3000.0f;
    const float RETREAT_START_DISTANCE = 1500.0f;
    const float RETREAT_END_DISTANCE = 1800.0f;

    const float SEARCH_RANGE = 5000.0f;

    const float BULLET_DETECT_RANGE = 1000.0f;

    const float DODGE_SPEED = 2000.0f;
    const float DODGE_DURATION = 0.4f;
    const float DODGE_COOLDOWN = 3.0f;

    const float MAX_HP = 15.0f;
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
    collideSphereE = new CollideSphereE(VECTOR3(0.0f, 0.0f, 0.0f), 90.0f);
	health = MAX_HP;
	maxHP_ = MAX_HP;

    attackState = AttackState::WAIT;
    stateTimer = 0.0f;
    changeStrafeDirTime = 3.0f;

    velocity = VECTOR3(0, 0, 0);
    moveState = MoveState::STOP;
    strafeTimer = 0.0f;
    strafeDir = 1;

    dodgeDirection = VECTOR3(0, 0, 0);
    dodgeTimer = 0.0f;
    dodgeCooldownTimer = 0.0f;

    isAlive = true;
}

Enemy::~Enemy()
{
	delete capsule;
    delete collideSphereE;
}

void Enemy::Update()
{
    float deltaTime = Time::DeltaTime();

    if (dodgeCooldownTimer > 0.0f)
    {
       dodgeCooldownTimer -= deltaTime;
       if (dodgeCooldownTimer <= 0.0f)
           dodgeCooldownTimer = 0.0f;

    }

    Broom* broom = FindGameObject<Broom>();

    if (broom == nullptr || !broom->IsAlive())
    {
        moveState = MoveState::STOP;
        attackState = AttackState::WAIT;
        stateTimer = 0.0f;
        velocity = VECTOR3(0.0f, 0.0f, 0.0f);
        return;
    }

    VECTOR3 toPlayer = broom->GetPosition() - position;
    float distance = toPlayer.Size();;

    if (distance > SEARCH_RANGE)
    {
        moveState = MoveState::STOP;
        attackState = AttackState::WAIT;
        stateTimer = 0.0f;
        velocity = VECTOR3(0.0f, 0.0f, 0.0f);
        return;
    }

    MagicBullet* playerBullet = FindThreateningBullet();
    VECTOR3 pBulletPos = VECTOR3(0, 0, 0);
    if (playerBullet != nullptr && moveState != MoveState::DODGE && 
        attackState == AttackState::WAIT && dodgeCooldownTimer <= 0.0f)
    {
        pBulletPos = playerBullet->GetPosition();
        StartDodge(playerBullet);
    }
    
#if DEBUG_MODE 
    ImGui::Begin("TureateningBullet");
    ImGui::Text("position: X: %.2f, Y: %.2f, Z: %.2f",
        pBulletPos.x, pBulletPos.y, pBulletPos.z);
    ImGui::End();
#endif

    UpdateMovement(deltaTime);

    Stage* stage = FindGameObject<Stage>();
    VECTOR3 pushVec = stage->CollideSphere(position + collideSphereE->position, collideSphereE->radius);
    position += pushVec;
    //もう一回やる
    pushVec = stage->CollideSphere(position + collideSphereE->position, collideSphereE->radius);
    position += pushVec;

    VECTOR3 hitPos;
    VECTOR3 nextPos = position + velocity * deltaTime;
    if (velocity.y < 0.0f)
    {
        //スイープ判定
        if (stage->CollideRay(position + VECTOR3(0, 120, 0), nextPos + VECTOR3(0, -0.1, 0), &hitPos)) {
            position = hitPos;
            return;
        }
    }

    if (moveState != MoveState::DODGE)
    {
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
    }

#if DEBUG_MODE
    ImGui::Begin("EnemyHealth");
    ImGui::Text("HP: %f", health);
    ImGui::End();
#endif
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
    if (stateTimer >= WAIT_STATE_DURATION)
    {
        stateTimer = 0.0f;
        attackState = AttackState::WINDUP;
        return;
    }

    UpdateAimToPlayer(deltaTime);
}

void Enemy::UpdateWindup(float deltaTime)
{
    stateTimer += deltaTime;
    if (stateTimer >= WINDUP_STATE_DURATION)
    {
        stateTimer = 0.0f;
        attackState = AttackState::ATTACKING;
        return;
    }

    if (stateTimer <= AIM_DURATION)
    {
        UpdateAimToPlayer(deltaTime);
    }
}

void Enemy::UpdateAttacking(float deltaTime)
{
    new EnemyBullet(VECTOR3(position.x, position.y + 100, position.z), rotation, VECTOR3(0, 0, -3000), 15, 5);

    attackState = AttackState::RECOVERY;
}

void Enemy::UpdateRecovery(float deltaTime)
{
    stateTimer += deltaTime;
    if (stateTimer >= RECOVERY_STATE_DURATION)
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

MagicBullet* Enemy::FindThreateningBullet()
{
    auto playerBullets = FindGameObjects<MagicBullet>();

    float nearestDist = 99999.0f;
    MagicBullet* nearestBullet = nullptr;

    for (MagicBullet* bl : playerBullets)
    {
        /*if (bl == nullptr)
            continue;*/

        //float distance = VSize(bl->GetPosition() - position);
        VECTOR3 toEnemy = position - bl->GetPosition();
        float distance = VSize(toEnemy);

        if (distance > BULLET_DETECT_RANGE)
            continue; 

        if (distance < 0.0001f)
            return bl;

        toEnemy = toEnemy.Normalize();
        float dotProduct = VDot(bl->GetDirection(), toEnemy);

        if (dotProduct < 0.9)
            continue;

        if (nearestDist > distance)
        {
            nearestBullet = bl;
            nearestDist = distance;
        }
    }

    return nearestBullet;
}

void Enemy::UpdateMovement(float deltaTime)
{
    if (attackState != AttackState::WAIT)
    {
        velocity = VECTOR3(0, 0, 0);
        return;
    }

    Broom* broom = FindGameObject<Broom>();

    VECTOR3 toPlayer = broom->GetPosition() - position;
    float distance = toPlayer.Size();
    VECTOR3 up = VECTOR3(0, 1, 0);
    VECTOR3 cross = VECTOR3(0, 0, 0);

    switch (moveState)
    {
    case MoveState::APPROACH:
        toPlayer = toPlayer.Normalize();
        velocity = toPlayer * MOVE_SPEED;

        if (distance < APPROACH_END_DISTANCE)
        {
            strafeTimer = 0.0f;
            changeStrafeDirTime = GetRand(3) + 4;
            moveState = MoveState::STRAFE;
            return;
        }

   
        break;

    case MoveState::RETREAT:
        toPlayer = toPlayer.Normalize();
        velocity = -toPlayer * MOVE_SPEED;

        if (distance > RETREAT_END_DISTANCE)
        {
            changeStrafeDirTime = GetRand(3) + 3;
            strafeTimer = 0.0f;
            moveState = MoveState::STRAFE;
            return;
        }
        break;

    case MoveState::STRAFE:
        strafeTimer += deltaTime;

        //プレイヤーへの方向ベクトルとY方向への垂直ベクトルの外積を求めて、横方向への垂直ベクトルを取得  
        cross = VCross(up, toPlayer);

        if (strafeTimer >= changeStrafeDirTime)
        {
            strafeDir = -strafeDir;
            changeStrafeDirTime = GetRand(3) + 3;
            strafeTimer = 0.0f;
        }

      /*  ImGui::Begin("timer");
        ImGui::Text("%f", strafeTimer);
        ImGui::End();*/

        if (cross.Size() < 0.0001f)
        {
            VECTOR3 reference = VECTOR3(0, 1, 0);

            if (fabsf(up.y) > 0.9f)
            {
                reference = VECTOR3(1, 0, 0);
            }

            //cross = up.Cross(reference);
            cross = VCross(up, reference);
        }

        velocity = (cross.Normalize() * strafeDir) * STRAFE_SPEED;
               
     
        if (distance >APPROACH_START_DISTANCE)
        {
            moveState = MoveState::APPROACH;
            return;
        }

        if (distance < RETREAT_START_DISTANCE)
        {
            moveState = MoveState::RETREAT;
            return;
        }
        break;

    case MoveState::STOP:
        velocity = VECTOR3(0.0f, 0.0f, 0.0f);
        if (distance < SEARCH_RANGE)
        {
            moveState = MoveState::APPROACH;
            return;
        }
        break;

    case MoveState::DODGE:
        dodgeTimer += deltaTime;

        velocity = dodgeDirection * DODGE_SPEED;

        if (dodgeTimer >= DODGE_DURATION)
        {
            moveState = MoveState::STOP;
            dodgeCooldownTimer = DODGE_COOLDOWN;
        }
    }

    position += velocity * deltaTime;
}

void Enemy::StartDodge(MagicBullet* bullet)
{
    VECTOR3 up = VECTOR3(0, 1, 0);

    VECTOR3 cross = VCross(up, bullet->GetDirection());

    if (cross.Size() < 0.0001f)
    {
        cross = VCross(VECTOR3(1, 0, 0), bullet->GetDirection());
    }

    int dodgeRandDir = GetRand(1);

    if (dodgeRandDir == 0)
    {
        dodgeDirection = cross.Normalize();
    }
    else
    {
        dodgeDirection = -cross.Normalize(); 
    }

    dodgeTimer = 0.0f;
    moveState = MoveState::DODGE;
}

