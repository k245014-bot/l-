#include "bellOrder.h"
#include "../../../Common/Effect/effectManager.h"
#include "../../../main/mainControl.h"

BellOrder::BellOrder()
{

	effect->LoadMovie("ベルフラッシュ_1.avi",   "FIRST_NAVI_STANDBY");
	effect->LoadMovie("ベルフラッシュ_2.avi", "FIRST_NAVI_DELETE");
	effect->LoadMovie("ベルフラッシュ_3.avi", "SECOND_NAVI_STANDBY");
	effect->LoadMovie("ベルフラッシュ_4.avi", "SECOND_NAVI_DELETE");
	effect->LoadMovie("ベルフラッシュ_5.avi", "THIRD_NAVI_STANDBY");
	effect->LoadMovie("ベルフラッシュ_6.avi", "THIRD_NAVI_DELETE");

	for (int i = 0; i < 3; i++)
	{
		hit[i] = false;
	}
}

BellOrder::~BellOrder()
{
}

void BellOrder::Update()
{
	if (hit[0] == false)
	{
		effect->Loop("FIRST_NAVI_STANDBY", 1000, 2000);
	}
	

	effect->Stop("SECOND_NAVI_STANDBY");
	effect->Stop("THIRD_NAVI_STANDBY");

	if (mainData != nullptr)
	{
		if (mainData->GetInputActive(mainData->MIDDLE))
		{
			if (hit[0] == false)
			{
				effect->CreateAfterEfect(CENTER_NAVI_POSITION, "FIRST_NAVI_DELETE");
				effect->Delete("FIRST_NAVI_STANDBY");
				hit[0] = true;
			}
		}
	}
	
}

void BellOrder::NaviSet_213()
{
	//画面にナビを作成
	effect->CreateAfterEfect(LEFT_NAVI_POSITION, "SECOND_NAVI_STANDBY",175);
	effect->CreateAfterEfect(CENTER_NAVI_POSITION, "FIRST_NAVI_STANDBY");
	effect->CreateAfterEfect(RIGHT_NAVI_POSITION, "THIRD_NAVI_STANDBY",150);

	//mainData.get
}

void BellOrder::NaviScucees()
{
}
