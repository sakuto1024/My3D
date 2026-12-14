#include "GameUI.h"
#include "Enemy.h"
#include "Broom.h"

GameUI::GameUI()
{
    SetDrawOrder(-100);
}

GameUI::~GameUI()
{
}

void GameUI::Draw()
{
	DrawLockOnMarker();
	DrawHealthGauge();
	DrawMPGauge();
}

void GameUI::DrawLockOnMarker()
{
	Broom* broom = FindGameObject<Broom>();
	if (broom == nullptr)
		return;

	Enemy* lockOnTarget = broom->GetLockOnTarget();
	if (lockOnTarget == nullptr)
		return;

	if (CheckCameraViewClip(lockOnTarget->GetPosition()))
		return;

	VECTOR3 markerPos = ConvWorldPosToScreenPos(lockOnTarget->GetPosition());

	DrawCircle(markerPos.x, markerPos.y, 10.0f, GetColor(252, 200, 0), FALSE);
}

void GameUI::DrawHealthGauge()
{
	Broom* broom = FindGameObject<Broom>();
	if (broom == nullptr)
		return;

	float maxHealth = broom->GetMaxHealth();
	float currentHealth = broom->GetHealth();

	DrawGauge(10, 20, 20, 20, currentHealth, maxHealth, GetColor(183, 40, 46));
}

void GameUI::DrawMPGauge()
{
	Broom* broom = FindGameObject<Broom>();
	if (broom == nullptr)
		return;

	float maxMP = broom->GetMaxMP();
	float currentMP = broom->GetMP();

	DrawGauge(10, 50, 20, 20, currentMP, maxMP, GetColor(38, 73, 157));
}

void GameUI::DrawGauge(int x, int y, int width, int height, float currentValue, float maxValue, unsigned int color)
{
	DrawBox(x, y, width + (5 * maxValue), y + height, GetColor(128, 128, 128), TRUE);
	DrawBox(x + 2, y + 2, (width - 2) + (5 * maxValue), y + height - 2, GetColor(50, 50, 50), TRUE);
	DrawBox(x + 2, y + 2, (width - 2) + (5 * currentValue), y + height - 2, color, TRUE);
	/*
	DrawBox(8, 58, 12 + (5 * START_PLAYER_MANA), 77, GetColor(128, 128, 128), TRUE);
	DrawBox(10, 60, 10 + (5 * GetMana()), 75, GetColor(0, 0, 255), TRUE);
	DrawBox(8, 88, 12 + (5 * START_PLAYER_STAMINA), 107, GetColor(128, 128, 128), TRUE);
	DrawBox(10, 90, 10 + (5 * GetStamina()), 105, GetColor(0, 100, 0), TRUE);*/
}
