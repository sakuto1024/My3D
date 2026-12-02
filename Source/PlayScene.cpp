#include "PlayScene.h"
#include "Player.h"
#include "Stage.h"
#include "Golem.h"
#include "Goblin.h"
#include "Camera.h"
#include "Light.h"
#include "GameUI.h"

PlayScene::PlayScene()
{
	//new Player(VECTOR3(0, 0, 0), 0);
	//new Golem(VECTOR3(-200, 100, 100), 180 * DegToRad);
	//new Goblin(VECTOR3(100, 100, 100), 180 * DegToRad);
	//new Goblin(VECTOR3(300, 100, 100), 180 * DegToRad);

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
	if (Input::IsKeyOnTrig(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}
}

void PlayScene::Draw()
{
	DrawString(0, 0, "PLAY SCENE", COL_WHITE);
	DrawString(100, 400, "Push [T]Key To Title", COL_WHITE);
}
