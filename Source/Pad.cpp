#include "Pad.h"
#include "../ImGui/imgui.h"


Pad::Pad()
{
}

Pad::~Pad()
{
}

void Pad::Update()
{
	GetJoypadXInputState(DX_INPUT_PAD1, &inputState);

	ImGui::Begin("PAD");
	int x = inputState.ThumbLX;
	int y = inputState.ThumbLY;
	ImGui::InputInt("X", &x);
	ImGui::InputInt("Y", &y);
	ImGui::End();
}

float Pad::LStickX()
{
	int x = inputState.ThumbLX;

	x = 

	return x;
}
