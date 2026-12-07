#include "PlayScene.h"

#include "Sub/SubA/SubAManager.h"
#include "main/mainControl.h"
#include "main/flagLottery.h"
#include "Common/CameraEditor/CameraEditor.h"
#include "Common/Input/inputManager.h"
#include "Common/Effect/effectManager.h"

PlayScene::PlayScene()
{
	new InputManager;
	new SubAManager;

	new MainControl;

	effect = new EffectManager;

	effect->SetDrawOrder(10);

	flag = new FlagLottery;

	cameraEditor = nullptr;
	num = -1;
	hImage = 0;

	effect->LoadMovie("星の翼スンスン実況(規制対策版).mp4", SUNSUN);
	effect->LoadMovie("test.mp4", TEST);
	effect->LoadMovie("SBB.mp4", SBB);
	effect->LoadEffect("data/effect/aura02.efk", AURA);

	effect->LoadMovie("bell.avi", BELL_A);
	effect->LoadMovie("bell_1.avi", BELL_B);
	effect->LoadMovie("ベルフラッシュ 2.avi", BELL_C);
	effect->LoadMovie("ベルフラッシュ.avi", BELL_D);

	//effect->CreateAfterEfect(VECTOR3(300, 200, 0),BELL_D, false);

	//effect->Create3D(VECTOR3(0, 90, -6000), AURA, nullptr, 1.0f, 10.0f);
}

PlayScene::~PlayScene()
{
	delete flag;
}

void PlayScene::Update()
{
	if (CheckHitKey(KEY_INPUT_T)) {
		SceneManager::ChangeScene("TITLE");
	}

	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		flag->SetRand();
		num = flag->GetSymbol();
	}

	if (CheckHitKey(KEY_INPUT_1))
	{
		flag->Reset();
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
