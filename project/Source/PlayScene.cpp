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

	effect->LoadMovie("¯‚Ì—ƒƒXƒ“ƒXƒ“ŽÀ‹µ(‹K§‘Îô”Å)", SUNSUN);
	effect->LoadMovie("test", TEST);
	effect->LoadMovie("SBB", SBB);
	effect->LoadEffect("data/effect/aura.efk", AURA);
	//effect->CreateAfterEfect(VECTOR3(100, 200, 0), SUNSUN, false);

	effect->Create3D(VECTOR3(0, 90, -6000), AURA, nullptr, 1.0f, 10.0f);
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

	//effect->Loop(SUNSUN);
}

void PlayScene::Draw()
{
	//DrawGraph(0, 0, housingImage, true);
	DrawString(0, 0, "PLAY SCENE", GetColor(255, 255, 255));
	DrawString(100, 400, "Push [T]Key To Title", GetColor(255, 255, 255));
	
	DrawFormatString(0, 100, GetColor(255, 255, 255), "% d", num);
}
