#include "Pad.h"
#include "../ImGui/imgui.h"

#define DEBUG_MODE false

Pad::Pad()
{
	DontDestroyOnSceneChange();
}

Pad::~Pad()
{
}

void Pad::Update()
{
	prevState = inputState;
	GetJoypadXInputState(DX_INPUT_PAD1, &inputState);

	if (CheckHitKey(KEY_INPUT_D))
	{
		inputState.ThumbLX = 32767;
	}
	if (CheckHitKey(KEY_INPUT_A))
	{
		inputState.ThumbLX = -32767;
	}
	if (CheckHitKey(KEY_INPUT_W))
	{
		inputState.ThumbLY = 32767;
	}
	if (CheckHitKey(KEY_INPUT_S))
	{
		inputState.ThumbLY = -32767;
	}

	if (CheckHitKey(KEY_INPUT_RIGHT))
	{
		inputState.ThumbRX = 32767;
	}
	if (CheckHitKey(KEY_INPUT_LEFT))
	{
		inputState.ThumbRX = -32767;
	}
	if (CheckHitKey(KEY_INPUT_UP))
	{
		inputState.ThumbRY = -32767;
	}
	if (CheckHitKey(KEY_INPUT_DOWN))
	{
		inputState.ThumbRY = 32767;
	}

	if (CheckHitKey(KEY_INPUT_E))
	{
		inputState.Buttons[ATTACK] = 1;
	}

	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		inputState.Buttons[UP] = 1;
	}

	if (CheckHitKey(KEY_INPUT_LSHIFT))
	{
		inputState.Buttons[DOWN] = 1;
	}

	if (CheckHitKey(KEY_INPUT_Q))
	{
		inputState.Buttons[SWITCH_MAGIC] = 1;
	}

	if (CheckHitKey(KEY_INPUT_LCONTROL))
	{
		inputState.Buttons[BOOST] = 1;
	}

	if (CheckHitKey(KEY_INPUT_R))
	{
		inputState.Buttons[RIDE] = 1;
	}

	if (CheckHitKey(KEY_INPUT_F))
	{
		inputState.Buttons[LOCK_ON] = 1;
	}

#if DEBUG_MODE
	ImGui::Begin("PAD");
	int x = inputState.ThumbLX;
	int y = inputState.ThumbLY;
	ImGui::InputInt("X", &x);
	ImGui::InputInt("Y", &y);
	ImGui::End();
#endif
}

float IntToRange(int n)
{
	float ret = n / 32767.0f;
	if (ret < -1.0f)
		ret = -1.0f;
	if (ret > -0.2 && ret < 0.2f)
	{
		ret = 0.0f;  //中央付近を無視
	}
	return ret;
}

float Pad::LStickX()
{
	return IntToRange(inputState.ThumbLX);
}

float Pad::LStickY()
{
	return IntToRange(inputState.ThumbLY);
}

float Pad::RStickX()
{
	return IntToRange(inputState.ThumbRX);
}

float Pad::RStickY()
{
	return IntToRange(inputState.ThumbRY);
}

bool Pad::Pushed(int id)
{
	return inputState.Buttons[id] != 0;
}

bool Pad::PushTrigger(int id)
{
	return prevState.Buttons[id] == 0 && inputState.Buttons[id] != 0;
}





