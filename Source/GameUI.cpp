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
