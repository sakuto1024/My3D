#pragma once
#include "Object3D.h"

class Camera : public Object3D {
public:
	Camera();
	~Camera();
	void Update() override;
	void Draw() override;  //SetCameraをやるため
	void SetPlayerPosition(VECTOR3 pos) { lookPos = pos; }
	VECTOR3 Forward();
	void Delay(float time = 0.3f);
	void Shake(float rat = 20.0f, float time = 0.5f);
private:
	VECTOR3 lookPos;
	float fov;  //画角
	float delayTime;  //遅延時間
	float delayElapseTime;  //遅延の経過時間

	float shake;
	float shakeTime;
};