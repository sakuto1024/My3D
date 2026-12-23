#include "PlayScene.h"
#include "Player.h"
#include "Stage.h"
#include "Golem.h"
#include "Goblin.h"
#include "Camera.h"
#include "Light.h"
#include "GameUI.h"
#include "Broom.h"
#include "Screen.h"

PlayScene::PlayScene()
{
    isGameOver = false;

    new Stage();
    new Camera();
    new Light();
    new GameUI();
}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
    // タイトルへ戻る
    if (Input::IsKeyOnTrig(KEY_INPUT_T))
    {
        SceneManager::ChangeScene("TITLE");
        return;
    }

    // ゲームオーバー判定
    Broom* broom = FindGameObject<Broom>();

    if (broom != nullptr && broom->IsDeathAnimationFinished())
    {
        isGameOver = true;
    }

    // ゲームオーバー時のリトライ処理
    if (isGameOver)
    {
        if (Input::IsKeyOnTrig(KEY_INPUT_R))
        {
            SceneManager::ChangeScene("PLAY");
            return;
        }
    }
}

void PlayScene::Draw()
{
    //SetFontSize(20);
    //DrawString(0, 0, "PLAY SCENE", COL_WHITE);
    //DrawString(100, 400, "Push [T]Key To Title", COL_WHITE);

    if (isGameOver)
    {
        // GAME OVERの表示
        SetFontSize(60);

        const char message[] = "GAME OVER";
        int width = GetDrawStringWidth(message, sizeof(message) - 1);

        DrawString(
            (Screen::WIDTH - width) / 2,
            (Screen::HEIGHT - 60) / 2,
            message,
            COL_RED
        );

        // リトライ操作の説明
        SetFontSize(24);

        const char retryMessage[] = "Press [R] to Retry";
        int retryWidth = GetDrawStringWidth(
            retryMessage, sizeof(retryMessage) - 1
        );

        DrawString(
            (Screen::WIDTH - retryWidth) / 2,
            Screen::HEIGHT / 2 + 60,
            retryMessage,
            COL_WHITE
        );

        SetFontSize(20);
    }
}