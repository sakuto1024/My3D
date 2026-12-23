#include "GameUI.h"
#include "Enemy.h"
#include "Broom.h"
#include "MagicBase.h"
#include "Screen.h"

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
	DrawCurrentMagic();
	DrawEnemyHealthGauge();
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

void GameUI::DrawCurrentMagic()
{
	Broom* broom = FindGameObject<Broom>();
	if (broom == nullptr)
		return;

	MagicBase* currentMagic = broom->GetCurrentMagic();
	if (currentMagic == nullptr)
		return;

	std::string magicName = currentMagic->GetName();
	float magicMPCost = currentMagic->GetMPCost();

	DrawFormatString(10, 610, GetColor(255, 255, 255), "%s", magicName.c_str());
	DrawFormatString(10, 630, GetColor(255, 255, 255), "MP Cost: %.1f", magicMPCost);
	if (!currentMagic->IsReady())
	{
		DrawFormatString(10, 650, GetColor(255, 0, 0), "Cooldown: %.2f", currentMagic->GetCooldownTimer());
	}
	else if (currentMagic->GetMPCost() > broom->GetMP())
	{ 
		DrawFormatString(10, 650, GetColor(255, 0, 0), "Not enough MP");
	}
	else
	{
		DrawFormatString(10, 650, GetColor(0, 255, 0), "Ready");
	}
}

void GameUI::DrawEnemyHealthGauge()
{
	auto enemies = FindGameObjects<Enemy>();
	for (Enemy* en : enemies)
	{
		if (!en->IsAlive())
			continue;

		VECTOR3 worldPos = en->GetPosition() + VECTOR3(0, 150, 0);

		if (CheckCameraViewClip(worldPos))
			continue;

		VECTOR3 screenPos = ConvWorldPosToScreenPos(worldPos);

		const float gaugeWidth = 100.0f;

		float left = screenPos.x - gaugeWidth / 2.0f;
		float right = screenPos.x + gaugeWidth / 2.0f;

		float currentHealth = en->GetHealth();
		float maxHealth = en->GetMaxHealth();

		float hpRate = currentHealth / maxHealth;

		DrawBox(left, screenPos.y - 4, right, screenPos.y + 4, GetColor(128, 128, 128), TRUE);
		DrawBox(left + 2, screenPos.y - 2, right - 2, screenPos.y + 2, GetColor(50, 50, 50), TRUE);
		DrawBox(left + 2, screenPos.y - 2, left + 2 + (right - left - 4) * hpRate, screenPos.y + 2, GetColor(183, 40, 46), TRUE);
	}
}
