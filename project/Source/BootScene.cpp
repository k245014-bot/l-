#include "BootScene.h"
#include "Common/SoundManager.h"
#include "Common/Effect/effectManager.h"

BootScene::BootScene()
{
	/*SoundManager* sound = new SoundManager();
	sound->DontDestroyOnSceneChange();*/

	EffectManager* effect = new EffectManager();
	effect->DontDestroyOnSceneChange();
}

BootScene::~BootScene()
{
}

void BootScene::Update()
{
	SceneManager::ChangeScene("TITLE"); // ‹N“®‚ªI‚í‚Á‚½‚çTitle‚ğ•\¦
}

void BootScene::Draw()
{
}
