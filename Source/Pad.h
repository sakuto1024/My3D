#pragma once
#include "../Library/GameObject.h"

class Pad : public GameObject {
public:
	Pad();
	~Pad();
	void Update() override;
	float LStickX();  //Lスティックを横に倒した量(-1.0～1.0)
private:
	XINPUT_STATE inputState;
};