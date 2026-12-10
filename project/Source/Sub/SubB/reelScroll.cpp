#include "reelScroll.h"
#include "../../Screen.h"
#include "../../Common/imageSynthesis.h"
#include "../../main/mainControl.h"
#include "../../main/reel.h"

ReelScroll::ReelScroll()
{

	position.x = Screen::WIDTH / 3;
	position.y = Screen::HEIGHT / 2 - 86.0f;

	is = new ImageSynthesis;

	//ベースの画像
	int line = LoadGraph("data/texture/20.png");

	GetGraphSize(line, &imageW, &imageH);

	//合わせる画像
	symbolHandle.emplace(1, LoadGraph("data/texture/maobell_08.png"));
	symbolHandle.emplace(2, LoadGraph("data/texture/replay.png"));
	symbolHandle.emplace(3, LoadGraph("data/texture/suika04.png"));
	symbolHandle.emplace(4, LoadGraph("data/texture/cherry.png"));
	symbolHandle.emplace(5, LoadGraph("data/texture/macon.png"));
	symbolHandle.emplace(6, LoadGraph("data/texture/bar_3.png"));
	symbolHandle.emplace(7, LoadGraph("data/texture/red_7.png"));
	symbolHandle.emplace(8, LoadGraph("data/texture/bar_2.png"));

	//合わせた画像のハンドラ
	symbolListImage[0] = is->Create(line, mainData->GetReelData()->GetReel(), symbolHandle, 1, SYMBOL_SIZE);
	symbolListImage[1] = is->Create(line, mainData->GetReelData()->GetReel(), symbolHandle, 2, SYMBOL_SIZE);
	symbolListImage[2] = is->Create(line, mainData->GetReelData()->GetReel(), symbolHandle, 3, SYMBOL_SIZE);

	
	reelHandle = LoadGraph("data/texture/reel2.png");

	GetGraphSize(reelHandle, &reelW, &reelH);

	position.x += (reelW / 3);
}

ReelScroll::~ReelScroll()
{
	delete is;
}

void ReelScroll::Update()
{
}

void ReelScroll::Draw()
{

	DrawGraph((int)position.x, (int)position.y, reelHandle, true);

	//リールの描画
	for (int i = 0; i < 3; i++)
	{
		DrawRectGraph((int)position.x + (170 * i), (int)position.y, 0, mainData->GetReelData()->GetCell(i) + imageH, 140, SYMBOL_SIZE * 3, symbolListImage[i], true);
		DrawRectGraph((int)position.x + (170 * i), (int)position.y, 0, mainData->GetReelData()->GetCell(i), 140, SYMBOL_SIZE * 3, symbolListImage[i], true);

	}



}
