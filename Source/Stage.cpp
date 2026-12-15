#include "Stage.h"
#include <assert.h>
#include <fstream>
#include <assert.h>
#include "Player.h"
#include "Goblin.h"
#include "Golem.h"
#include "StageObject.h"
#include "../ImGui/imgui.h"
#include "Broom.h"
#include "Enemy.h"

#define DEBUG_MODE false

Stage::Stage()
{
	hModel = MV1LoadModel("data/models/Stage/Stage00.mv1");
	assert(hModel > 0);
	MV1SetupCollInfo(hModel, -1);

	ReadMappingData(0);
}

Stage::~Stage()
{
}

void Stage::Update()
{
}

void Stage::Draw()
{
	MV1DrawModel(hModel);
}

bool Stage::CollideRay(VECTOR3 start, VECTOR3 end, VECTOR3* hit)
{
	bool ret = false;
	VECTOR3 tmpPos = end;  //今までで一番startに近いもの

	MV1_COLL_RESULT_POLY result = MV1CollCheck_Line(hModel, -1, start, end);
	if (result.HitFlag > 0) {
		tmpPos = result.HitPosition;
		ret = true;
	}
	std::list<StageObject*> objs = FindGameObjects<StageObject>();
	for (StageObject* ob : objs){
		VECTOR3 hitPos;
		bool res = ob->CollideRay(start, end, &hitPos);
		if (res){
			//  tmpPosと、hitPosで、startに近いほうをtmpPosに代入する
			float tmpFar = VSize(tmpPos - start);
			float hitFar = VSize(hitPos - start);

			if (hitFar < tmpFar){
				tmpPos = hitPos;
			}
			ret = res;
		}
	}
	if (ret && hit != nullptr){
		*hit = tmpPos;
	}
	return ret;
}

VECTOR3 Stage::CollideSphere(VECTOR3 center, float radius)
{
	VECTOR3 ret = VECTOR3(0, 0, 0);
	//DrawSphere3D(center, radius, 10, GetColor(255, 0, 0), GetColor(255, 0, 0), FALSE);

	MV1_COLL_RESULT_POLY_DIM result = MV1CollCheck_Sphere(hModel, -1, center, radius);
	for (int i = 0; i < result.HitNum; i++) {
		if (result.Dim[i].Normal.y > cosf(30.0f * DegToRad))
			continue;
		//ToDo:横向きの壁には充てるけど、上向きの壁には当てない
		//result.Dim[i].HitPosition; //あたった座標
		VECTOR3 pushDir = center - result.Dim[i].HitPosition;
		float dist = pushDir.Size();  //中心から壁までの距離
		VECTOR3 push = pushDir.Normalize() * (radius - dist);
		//return push;  //ToDo:複数のポリゴンのうち一番長いものを返すべき
		//pudhがretより長ければ、ret = push;

		if (push.Size() > ret.Size()) {
			ret = push;
		}
	}

	MV1CollResultPolyDimTerminate(result);
	//StageObjectもみる
	std::list<StageObject*> objs = FindGameObjects<StageObject>();
	for (StageObject* ob : objs) {
		VECTOR3 push = ob->CollideSphere(center, radius);

		if (push.Size() > ret.Size()){
			ret = push;
		}
	}

	return ret;
}

void Stage::ReadMappingData(int stageNo)
{
	struct Header {
		char chunk[4]; // "MAPD"
		int CharaInfoNum; // キャラデータの数
		int ObjectInfoNum; // オブジェクトデータの数
		int EventInfoNum; // イベントデータの数
		VECTOR PlayerPosition; // プレイヤー座標
		float PlayerAngle; // プレイヤーのY軸回転
		int RenderType; // レンダリング方法
		int ClearCondition; // クリア条件
		int killCharaNum; // 倒すべき敵の数
		int killTargetChara; // 倒すべき敵の番号
	};
	struct CharaInfo {
		int id; // 種類(1:Goblin, 2:Bee, 3:Golem, 4:RedGoblin
		VECTOR position; // 座標
		float angle; // Y軸回転
	};
	struct ObjectInfo {
		int id; // 種類
		VECTOR position; // 座標
		VECTOR rotation; // 回転
		VECTOR scale; // 拡縮
	};
	struct EventInfo {
		int type; // 種類
		VECTOR position; // 中心座標
		VECTOR area; // 範囲
		int bgm; // 曲番号
		int objectNum; // オブジェクトの数
		int object[8]; // オブジェクトの番号
	};

	std::ifstream ifs("data/models/Stage/Stage00.dat", std::ios::binary);
	assert(ifs);

	Header h;
	ifs.read((char*)&h, sizeof(h));
	//new Player(h.PlayerPosition, h.PlayerAngle);
	new Broom(VECTOR3(0, 300, 0));
	
	new Enemy(VECTOR3(0, 1600, 300), 0.0f);
	new Enemy(VECTOR3(-200, 1400, 200), 0.0f);
	new Enemy(VECTOR3(200, 1400, 200), 0.0f);

	for (int c = 0; c < h.CharaInfoNum; c++)
	{
		CharaInfo chr;
		ifs.read((char*)&chr, sizeof(chr));
		switch (chr.id)
		{
		case 1:
			//new Goblin(chr.position, chr.angle);
			break;
		case 2:
			//new Goblin(chr.position, chr.angle);
			break;
		case 3:
			//new Golem(chr.position, chr.angle);
			break;
		case 4:
			//new Golem(chr.position, chr.angle);
			break;
		}

		/*if (chr.id == 1)
			new Goblin(chr.position, chr.angle);
		if (chr.id == 2)
			new Goblin(chr.position, chr.angle);
		if (chr.id == 3)
			new Golem(chr.position, chr.angle);
		if (chr.id == 4)
			new Golem(chr.position, chr.angle);*/
	}
	
	for (int j = 0; j < h.ObjectInfoNum; j++)
	{
		ObjectInfo obj;
		ifs.read((char*)&obj, sizeof(obj));
#if !DEBUG_MODE
		new StageObject(obj.id, obj.position, obj.rotation, obj.scale);
#endif
	}
	ifs.close();
#if DEBUG_MODE
	new Goblin(VECTOR3(80, 103, 440), 0);
	new Goblin(VECTOR3(210, 103, 640), 0);
#endif
}
