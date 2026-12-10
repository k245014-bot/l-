#include "PlayScene.h"

#include "Sub/SubA/SubAManager.h"
#include "main/mainControl.h"
#include "main/flagLottery.h"
#include "Common/CameraEditor/CameraEditor.h"
#include "Common/Input/inputManager.h"
#include "Common/Effect/effectManager.h"

PlayScene::PlayScene()
{

	 new MainControl;


	new InputManager;
	 new SubAManager;

	//effect = new EffectManager;

	cameraEditor = nullptr;
	num = -1;
	hImage = 0;

	/*
	effect->LoadMovie("星の翼スンスン実況(規制対策版).mp4", SUNSUN);
	effect->LoadMovie("test.mp4", TEST);
	effect->LoadMovie("SBB.mp4", SBB);
	effect->LoadEffect("data/effect/aura02.efk", AURA);
	*/

	/*effect->LoadMovie("ベルフラッシュ.avi", "BELL_A");
	effect->LoadMovie("ベルフラッシュ_3.avi", "BELL_B");
	effect->LoadMovie("ベルフラッシュ_5.avi", "BELL_C");

	effect->CreateAfterEfect(VECTOR3(300, 200, 0),"BELL_A", false);
	effect->CreateAfterEfect(VECTOR3(300, 200, 0), "BELL_B", false);
	effect->CreateAfterEfect(VECTOR3(300, 200, 0), "BELL_C", false);*/

	//effect->Create3D(VECTOR3(0, 90, -6000), AURA, nullptr, 1.0f, 10.0f);
}

PlayScene::~PlayScene()
{
}

void PlayScene::Update()
{
	if (CheckHitKey(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}

	if (CheckHitKey(KEY_INPUT_LSHIFT) && CheckHitKey(KEY_INPUT_1))
	{
		if (cameraEditor == nullptr)
			cameraEditor = new CameraEditor;
	}
	else if (CheckHitKey(KEY_INPUT_LSHIFT) && CheckHitKey(KEY_INPUT_2))
	{
		if (cameraEditor != nullptr)
		{
			delete cameraEditor;
			cameraEditor = nullptr;
		}
	}

	if (CheckHitKey(KEY_INPUT_ESCAPE))
	{
		SceneManager::Exit();
	}

	//effect->Loop(BELL_D);
}

void PlayScene::Draw()
{
	//DrawGraph(0, 0, housingImage, true);
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
	
	DrawFormatString(0, 100, GetColor(255, 255, 255), "% d", num);
}
