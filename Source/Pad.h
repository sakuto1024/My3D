#pragma once
#include "../Library/GameObject.h"

class Pad : public GameObject {
public:
	Pad();
	~Pad();
	void Update() override;
	float LStickX();  //Lスティックを横に倒した量(-1.0～1.0)
	float LStickY();  //Lスティックを縦に倒した量(-1.0～1.0)
	float RStickX();  //Rスティックを横に倒した量(-1.0～1.0)
	float RStickY();  //Rスティックを縦に倒した量(-1.0～1.0)
	bool Pushed(int id); //idのボタンを押しているか
	bool PushTrigger(int id);  //idのボタンを押した瞬間か
	static const int ATTACK = XINPUT_BUTTON_RIGHT_SHOULDER;
	static const int UP = XINPUT_BUTTON_A;
	static const int DOWN = XINPUT_BUTTON_B;
	static const int SWITCH_MAGIC = XINPUT_BUTTON_Y;
	static const int BOOST = XINPUT_BUTTON_LEFT_SHOULDER;
	static const int RIDE = XINPUT_BUTTON_LEFT_THUMB;
	static const int LOCK_ON = XINPUT_BUTTON_RIGHT_THUMB;

private:
	XINPUT_STATE inputState;
	XINPUT_STATE prevState;
};