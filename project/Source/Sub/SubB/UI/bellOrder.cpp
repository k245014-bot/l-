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
	state = Navi_State::STADBY;
}

BellOrder::~BellOrder()
{
}

void BellOrder::Update()
{

	if (active == false)
	{
		return;
	}


	switch (state)
	{
	case BellOrder::STADBY:

		//effect->Loop("FIRST_NAVI_STANDBY", 1000, 2000);
		//effect->Stop("SECOND_NAVI_STANDBY");
		//effect->Stop("THIRD_NAVI_STANDBY");

		break;
	case BellOrder::FIRST_PUSH:
		break;
	case BellOrder::SECOND_PUSH:
		break;
	case BellOrder::THIRD_PUSH:
		break;
	}

//	OnReelStop()

}

void BellOrder::NaviSet_213()
{
	//画面にナビを作成
	/*effect->CreateAfterEfect(LEFT_NAVI_POSITION, "SECOND_NAVI_STANDBY",175);
	effect->CreateAfterEfect(CENTER_NAVI_POSITION, "FIRST_NAVI_STANDBY");
	effect->CreateAfterEfect(RIGHT_NAVI_POSITION, "THIRD_NAVI_STANDBY",150);

	active = true;*/

	NaviSet(2, 1, 3);

}

void BellOrder::NaviScucees()
{
	active = false; // DELETE動画の消去は仮置き3
}

void BellOrder::NaviSet(int left, int center, int right)
{
	int in[3] = { left, center, right };
	for (int i = 0; i < 3; i++)
	{
		if (in[i] < 1 || in[i] > 3) return;
	}
	if (left == center || center == right || left == right) return;

	VECTOR3 pos[3] = { LEFT_NAVI_POSITION, CENTER_NAVI_POSITION, RIGHT_NAVI_POSITION };

	for (int i = 0; i < 3; i++)
	{
		order[i] = in[i];
		hit[i] = false;
		effect->CreateAfterEfect(pos[i], STANDBY_ID[order[i] - 1], START_TIME[order[i] - 1]);
	}

	pushedCount = 0;
	frame = 0;
	state = Navi_State::STADBY;
	active = true;
	HighlightNext();
}

void BellOrder::OnReelStop(int reel)
{
	if (active == false || reel < 0 || reel > 2)
	{
		return;
	}

	VECTOR3 pos[3] = { LEFT_NAVI_POSITION, CENTER_NAVI_POSITION, RIGHT_NAVI_POSITION };

	if (order[reel] != pushedCount + 1)
	{
		// 押し順ミス（仮置き2）: 残りのナビを消して終了
		for (int rank = pushedCount + 1; rank <= 3; rank++)
		{
			effect->Delete(STANDBY_ID[rank - 1]);
		}
		active = false;
		return;
	}

	hit[reel] = true;
	pushedCount++;
	effect->Delete(STANDBY_ID[order[reel] - 1]);
	effect->CreateAfterEfect(pos[reel], DELETE_ID[order[reel] - 1]);

	state = pushedCount == 1 ? Navi_State::FIRST_PUSH
		: pushedCount == 2 ? Navi_State::SECOND_PUSH
		: Navi_State::THIRD_PUSH;

	if (pushedCount >= 3)
		NaviScucees();
	else
		HighlightNext();
}


// 次に押す順位だけ Loop、それより後の順位は Stop（済んだ順位は触らない）
void BellOrder::HighlightNext()
{
	int target = pushedCount + 1;
	for (int rank = 1; rank <= 3; rank++)
	{
		if (rank < target) continue;
		if (rank == target)
			effect->Loop(STANDBY_ID[rank - 1], 1000, 2000);
		else
			effect->Stop(STANDBY_ID[rank - 1]);
	}
}
