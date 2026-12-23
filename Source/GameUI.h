#pragma once
#include "../Library/GameObject.h"


class GameUI : public GameObject
{
public:
    GameUI();
    ~GameUI() override;

    void Draw() override;
    void ShadowDraw() override {}

private:
    void DrawLockOnMarker();
    void DrawHealthGauge();
    void DrawMPGauge();
    void DrawGauge(int x, int y, int width, int height, float currentValue, float maxValue, unsigned int color);
    void DrawCurrentMagic();
	void DrawEnemyHealthGauge();
};