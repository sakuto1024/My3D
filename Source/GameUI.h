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
};