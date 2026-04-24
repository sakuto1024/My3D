#include "PlayScene.h"
#include "Player.h"
#include "Stage.h"
#include "Golem.h"
#include "Goblin.h"

PlayScene::PlayScene()
{
	new Player(VECTOR3(0, 0, 0), 0);
	new Stage();
	new Golem(VECTOR3(0, 50, 0), 0);
	new Goblin(VECTOR3(0, -50, 0), 0);
}


PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	if (Input::IsKeyOnTrig(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}
}

void PlayScene::Draw()
{
	DrawString(0, 0, "PLAY SCENE", COL_WHITE);
	DrawString(100, 400, "Push [T]Key To Title", COL_WHITE);
}
