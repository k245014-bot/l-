#pragma once
#include "../Library/SceneBase.h"

/// <summary>
/// ゲームプレイのシーンを制御する
/// </summary>

class  FlagLottery;
class CameraEditor;
class EffectManager;

class PlayScene : public SceneBase
{
public:
	PlayScene();
	~PlayScene();
	void Update() override;
	void Draw() override;
private:

	FlagLottery* flag;
	CameraEditor* cameraEditor;
	EffectManager* effect;
	int hImage;
	////筐体の画像
	//int housingImage;
	int num;

	enum Video_Data
	{
		SUNSUN=0,
		TEST,
		SBB,
		AURA,
		BELL_A,
		BELL_B,
		BELL_C,
		BELL_D,
	};

};
