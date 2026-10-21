#include "Camera.h"
#include "Pad.h"

Camera::Camera()
{
	rotation.y = 0.0f;
	fov = 60.0f * DegToRad;
	delayTime = 1.0f;
	delayElapseTime = delayTime;
}

Camera::~Camera()
{
}

void Camera::Update()
{
	delayElapseTime += Time::DeltaTime();

	if (CheckHitKey(KEY_INPUT_P)) {
		fov = 45.0f * DegToRad;
	}
	else {
		fov = 60.0f * DegToRad;
	}
	SetupCamera_Perspective(fov);
	
	//rotation.y += 1.0f * DegToRad;
	//右スティックの左右を見て、rotation.yを変える

	Pad* pad = FindGameObject<Pad>();

	rotation.y += 3.0f * DegToRad * pad->RStickX();
	rotation.x += 3.0f * DegToRad * pad->RStickY();

	if (rotation.x > 89.0f * DegToRad)
		rotation.x = 89.0f * DegToRad;

	if (rotation.x < -45.0f * DegToRad)
		rotation.x = -45.0f * DegToRad;

	float lx = pad->LStickX();
	float ly = pad->LStickY();
	float rx = pad->RStickX();
	float ry = pad->RStickY();
	if (lx != 0.0f || ly != 0.0f) //スティックを入れた
	{
		float playerAngle = atan2f(lx, ly);
		float camAngle = atan2f(rx, ry);
		VECTOR3 forward = Forward() * MGetRotY(playerAngle);  //プレイヤーの今の前方向ベクトル

		
	}
	
}

void Camera::Draw()
{
	VECTOR3 target = VECTOR3(0, 0, -600) * MGetRotX(rotation.x) * MGetRotY(rotation.y) + lookPos + VECTOR3(0, 150, 0);
	if (delayElapseTime < delayTime) {
		//遅れる処理
		float rate = delayElapseTime / delayTime;
		
		position = (target - position) * rate + position;
	}
	else {
		//position = VECTOR3(0, 0, -600) * MGetRotX(rotation.x) * MGetRotY(rotation.y) + lookPos + VECTOR3(0, 150, 0);

		position = target;
	}

	VECTOR3 camShadowBoxMin = VECTOR3(position.x - 3000.0f, -1.0f, position.z - 3000.0f);
	VECTOR3 camShadowBoxMax = VECTOR3(position.x + 3000.0f, position.y + 3000.0f, position.z + 3000.0f);

	ObjectManager::SetShadowBox(camShadowBoxMin, camShadowBoxMax);
	
	SetCameraPositionAndTarget_UpVecY(position, lookPos + VECTOR3(0, 250, 0));
}

VECTOR3 Camera::Forward()
{
	return VECTOR3(0, 0, 1) * MGetRotY(rotation.y);
}

void Camera::Delay(float time)
{
	delayTime = time;
	delayElapseTime = 0.0f;
}

