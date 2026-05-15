#include "Camera.h"
#include "Pad.h"

Camera::Camera()
{
	rotation.y = 0.0f;
}

Camera::~Camera()
{
}

void Camera::Update()
{
	//rotation.y += 1.0f * DegToRad;
	//右スティックの左右を見て、rotation.yを変える

	Pad* pad = FindGameObject<Pad>();

	rotation.y += 3.0f * DegToRad * pad->RStickX();
	rotation.x += 3.0f * DegToRad * pad->RStickY();

	if (rotation.x > 89.0f * DegToRad)
		rotation.x = 89.0f * DegToRad;

	if (rotation.x < -45.0f * DegToRad)
		rotation.x = -45.0f * DegToRad;
}

void Camera::Draw()
{
	VECTOR3 camPos = VECTOR3(0, 0, -600) * MGetRotX(rotation.x) * MGetRotY(rotation.y) + lookPos+VECTOR3(0, 150, 0);
	SetCameraPositionAndTarget_UpVecY(camPos, lookPos + VECTOR3(0, 250, 0));
}

VECTOR3 Camera::Forward()
{
	return VECTOR3(0, 0, 1) * MGetRotY(rotation.y);
}
