#include "reel.h"
#include "time.h"
#include "mainControl.h"
#include "reelTableBase.h"
#include "../Screen.h"
#include "../Common/csvReader.h"
#include "../Common/imageSynthesis.h"
#include "../Common/randomInput.h"
#include "../Common/input/inputManager.h"

Reel::Reel(MainControl* data)
{
	mainData = data;

	position.x = Screen::WIDTH  / 4 - 15.0f;
	position.y = Screen::HEIGHT / 2 - 86.0f;

	char filename[40];
	sprintf_s<40>(filename, "data/csv/reel/%03d.csv", 1);
	csv = new CsvReader(filename);

	for (int y = 0; y < csv->GetLines(); y++)
	{
		std::vector<int> line;
		for (int x = 0; x < csv->GetColumns(y); x++)
		{
			int c = csv->GetInt(y, x);
			line.push_back(c);
		}
		reel.push_back(line);
	}

	//小役用に値を代入
	symbol = reel;



	for (int i = 0; i < 10; i++)
	{
		sprintf_s<40>(filename, "data/csv/line/%02d.csv", i + 1);
		csv->AddFaile(filename);

		for (int y = 0; y < csv->GetLines(); y++)
		{
			std::vector<int> line;
			for (int x = 0; x < csv->GetColumns(y); x++)
			{
				int c = csv->GetInt(y, x);
				line.push_back(c);
			}

			hitSymbolLines[i].push_back(line);
		}

	}

	is = new ImageSynthesis;
	rand = new Random;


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
	reelData[Reel_ID::LEFT].symbolListImage = is->Create(line, symbol, symbolHandle, 1, SYMBOL_SIZE);
	reelData[Reel_ID::MIDDLE].symbolListImage = is->Create(line, symbol, symbolHandle, 2, SYMBOL_SIZE);
	reelData[Reel_ID::RIGHT].symbolListImage = is->Create(line, symbol, symbolHandle, 3, SYMBOL_SIZE);

	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	{
		reelData[i].cell = 0;
		reelData[i].stop = false;
		reelData[i].slip = false;
		reelData[i].slipStop = false;
		reelData[i].stopSpeed = 0;
		//reelData[i].scroll = -180.0f;
		//reelData[i].scroll = -SYMBOL_SIZE * 3;
		reelData[i].scroll = 0;
		reelData[i].slipCount = 0;
		//reelData[i].snapTarget = -180.0f;
		reelData[i].snapTarget = -SYMBOL_SIZE * 3;

		reelData[i].prevFrame = 0;

		reelData[i].currentFrame = 0;
	}


	first = false;

	hitSymbol = 0;
	resetTime = 0;
	pushWaitTime = 0;
	stopIndex = -1;
	reachSymbol = -1;
	previousStopIndex = -1;
	orderMissCount = -1;

	reelDelete = false;
	prevDelete = false;

	hImage = LoadGraph("data/texture/reel2.png");
	GetGraphSize(hImage, nullptr, &reelH);

	reelTable[Reel_ID::LEFT] = new ReelTableBase("data/csv/table/left/%02d.csv");
	reelTable[Reel_ID::MIDDLE] = new ReelTableBase("data/csv/table/middle/%02d.csv");
	reelTable[Reel_ID::RIGHT] = new ReelTableBase("data/csv/table/right/%02d.csv");

	orderTable[Reel_ID::LEFT] = new ReelTableBase("data/csv/table/order/left/%02d.csv");
	orderTable[Reel_ID::MIDDLE] = new ReelTableBase("data/csv/table/order/middle/%02d.csv");
	orderTable[Reel_ID::RIGHT] = new ReelTableBase("data/csv/table/order/right/%02d.csv");

	OrderMissTable[0] = new ReelTableBase("data/csv/table/order/miss/first/%02d.csv");
	OrderMissTable[1] = new ReelTableBase("data/csv/table/order/miss/second/%02d.csv");

	reelCover = LoadGraph("data/texture/reelBuller.png");
	reelHandle = LoadGraph("data/texture/unmei.png");
	
}

Reel::~Reel()
{
	delete csv;
	delete is;

	DeleteGraph(reelH);
	DeleteGraph(reelCover);
	DeleteGraph(hImage);

	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	{
		delete reelTable[i];
		delete orderTable[i];
	}
}

void Reel::Update()
{
	switch (mainData->GetState())
	{
		//リセット
	case MainControl::Main_State::STAY:

		Reset();

		break;
	case MainControl::Main_State::START:

		break;

	case MainControl::Main_State::SPEEN:

		first = true;

		for (int i = 0; i < Reel_ID::ID_NUM; i++)
		{
			Speen(i);
		}


		if (++pushWaitTime > 30)
		{
			for (int i = 0; i < Reel_ID::ID_NUM; i++)
			{
				//PushCheck(i);

				//リールを止める
				if (reelData[i].push == true)
				{
					Stop(i);
				}
			}

			pushWaitTime = 30;
		}

		if (AllReelStop() == true && AllSlipStop() == true)
		{
			resetTime += Time::DeltaTime();

			float rate = resetTime / RESET_WAIT_TIME;

			if (rate >= 1.0f)
			{
				for (int i = 0; i < Reel_ID::ID_NUM; i++)
				{
					FlameMove(i);
					ScrollCheck(i);
				}
				mainData->ResultCheck();
				resetTime = 0;

			}
		}

		break;

	case MainControl::Main_State::RESULT:


		if (HitSymbolCheck()== true)
		{
			mainData->SymbolAligned();
		}
		mainData->ResetCheck();

		Reset();

		break;

	}

	Scroll();

	bool pdelete = CheckHitKey(KEY_INPUT_R);
	
	if (pdelete && !prevDelete)
	{
		reelDelete = !reelDelete;
	}

	prevDelete = pdelete;



	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	{
		reelData[i].cell = ((int)reelData[i].scroll % imageH);
	}

}

void Reel::Draw()
{
	/*
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 125);
	SetDrawBlendMode(DX_BLENDMODE_ADD, 30);
	for (int i = 0; i < 10; i++)
	{
		DrawGraph((int)position.x - 400, (int)position.y - 300, reelHandle, true);
	}
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
	*/

	//if (!reelDelete)
	//{

	//	//SetDrawBlendMode(DX_BLENDMODE_ALPHA, 155);

	//	DrawGraph((int)position.x, (int)position.y, hImage, true);



	//	//リールの描画
	//	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	//	{
	//		//画像を少し大きくしたので
	//		//補正に18.0fを追加
	//		reelData[i].cell = ((int)reelData[i].scroll % imageH);




	//		DrawRectGraph((int)position.x + (165 * i), (int)position.y, 0, reelData[i].cell + imageH, 140, SYMBOL_SIZE * 3, reelData[i].symbolListImage, true);
	//		DrawRectGraph((int)position.x + (165 * i), (int)position.y, 0, reelData[i].cell, 140, SYMBOL_SIZE * 3, reelData[i].symbolListImage, true);

	//	}



	//	//SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);

	//}

	
	for (int y = 0; y < Reel_ID::ID_NUM; y++)
	{
		for (int x = 0; x < reel[y].size(); x++)
		{
			DrawFormatString(x * 40, y * 20 + 100, GetColor(255, 255, 255), "%2d", reel[y][x]);
		}
	}

	DrawFormatString(700,  0, GetColor(255, 255, 255), "%2d", hitSymbol);

}

void Reel::SetPush(int index, bool active)
{
	if (reelData[index].push == true)
	{
		return;
	}

	reelData[index].push = active;
}

void Reel::SetSymbol(int symbol)
{
	hitSymbol = symbol;
}

float Reel::GetStopLine(std::map<int, std::vector<std::vector<int>>> data, int frames)
{
	for (const auto& itr : data)
	{
		//当選した小役のcsvが来るまで回す
		if (itr.first != hitSymbol)
		{
			continue;
		}

		return itr.second[frames][0];
	}
}

void Reel::Reset()
{
	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	{
		reelData[i].stop = false;
		reelData[i].slipStop = false;
		reelData[i].push = false;
		pushWaitTime = 0;
		hitSymbol = 0;
		stopIndex = 0;
		reachSymbol = -1;
		reelData[i].stopLine = 0;
		reelData[i].symbolIndex = -1;
	}

	stopIndex = -1;
	previousStopIndex = 0;
	orderMissCount = -1;
}

void Reel::Speen(int index)
{
	if (reelData[index].stop == true)
	{
		return;
	}

	int totalSize = (int)SYMBOL_SIZE * reel.size();

	float speed = totalSize / LOOP_TIME;

	reelData[index].scroll -= speed * Time::DeltaTime();
}

void Reel::Stop(int index)
{
	if (reelData[index].slipStop == true)
	{
		return;
	}


	reelData[index].stop = true;

	if (reelData[index].stop == true && reelData[index].slip == false)
	{
		FlameMove(index);

		ScrollCheck(index);

		//小役の検索
		SearchSymbol(index, hitSymbol);

		ShitSelect(index);

		reelData[index].slip = true;

	}

	if (reelData[index].slip == true)
	{


		reelData[index].stopSpeed += Time::DeltaTime();

		//最大0.19いないに止める必要があるので、4分割する
		const float sumTime = reelData[index].slipCount * 0.0475f;

		//0.19秒で終了
		float rate = reelData[index].stopSpeed / sumTime;

		float easedRate = 1.0f - (1.0f - rate) * (1.0f - rate);

		//ターゲットに向かう
		reelData[index].scroll = Lerp(reelData[index].snapStart, reelData[index].snapTarget, easedRate);

		if (rate >= 1.0f || sumTime == 0)
		{
			reelData[index].scroll = reelData[index].snapTarget;

			//速度をリセット
			reelData[index].stopSpeed = 0;

			reelData[index].slip = false;
			reelData[index].slipStop = true;
		}
	}
}

void Reel::Gap(int index)
{
	auto copy = reel;

	for (int y = (int)reel.size() - 1; y > 0; y--)
	{
		reel[y][index] = reel[y - 1][index];
	}

	reel[0][index] = copy[copy.size() - 1][index];
}

void Reel::Scroll()
{
	/*if (first == false)
	{
		return;
	}*/

	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	{
		if (reelData[i].slip == false)
		{

			if (reelData[i].scroll <= -SYMBOL_SIZE * MAX_SYMBOL)
			{
				reelData[i].scroll += SYMBOL_SIZE * MAX_SYMBOL;
			}
		}

		FlameMove(i);

		ScrollCheck(i);

	}
}

float Reel::CalcNearScroll(float in_scroll)
{
	float flameIndex = roundf(-in_scroll / (float)SYMBOL_SIZE);

	return -flameIndex * (float)SYMBOL_SIZE;
}

void Reel::ShitSelect(int index)
{
	reelData[index].snapStart = -(reelData[index].prevFrame) * (float)SYMBOL_SIZE;
	reelData[index].snapTarget = -(reelData[index].prevFrame + reelData[index].slipCount) * (float)SYMBOL_SIZE;
}

void Reel::SearchSymbol(int index, int in_symbol)
{
	reelData[index].symbolIndex = GetSymbolFrame(reelData[index].currentFrame);


	int hit = 0;

	//押した順番
	stopIndex++;


	//押し順小役を引いた場合
	//if (hitSymbol >= 1 && hitSymbol <=8 || hitSymbol >= 16 && hitSymbol <=19)
	if (hitSymbol >= 16 && hitSymbol <= 19)
	{
		//csvで読み込む為に値を小さく
		int symbol = hitSymbol - 16;

		hit = orderTable[index]->GetOrderStopLine(reelData[index].symbolIndex, symbol, stopIndex, mainData->CorrectPressOrder(symbol,index));

		if (hit == -1 || orderMissCount > -1)
		{

			if (orderMissCount < 0)
			{
				orderMissCount = stopIndex;
			}

			hit = OrderMissTable[orderMissCount]->GetStopLine(reelData[index].symbolIndex, index);
		}
	}
	else
	{
		hit = reelTable[index]->GetStopLine(reelData[index].symbolIndex, hitSymbol, stopIndex);

	}
	


	////滑り数セット
	reelData[index].slipCount = hit;

	previousStopIndex = index;

}

void Reel::ScrollCheck(int index)
{
	if (reelData[index].currentFrame != reelData[index].prevFrame)
	{
		// 1コマ移動したよ！
		reelData[index].prevFrame = reelData[index].currentFrame;

		Gap(index);
	}
}

void Reel::FlameMove(int index)
{
	reelData[index].currentFrame = (int)floorf(-reelData[index].scroll / (float)SYMBOL_SIZE);
}

void Reel::ReelReset(int index)
{
	int gap = GetSymbolFrame(reelData[index].prevFrame);

	for (int i = 0; i < reel.size(); i++)
	{
		if (gap > 19)
		{
			gap -= reel.size();
		}

		if (gap < 0)
		{
			gap += reel.size();
		}

		reel[i][index] = symbol[gap][index];
		gap++;
	}
}

bool Reel::AllSlipStop()
{
	return (reelData[Reel_ID::LEFT].slipStop == true && reelData[Reel_ID::MIDDLE].slipStop == true && reelData[Reel_ID::RIGHT].slipStop == true);
}

bool Reel::AllReelStop()
{
	return (reelData[Reel_ID::LEFT].push == true && reelData[Reel_ID::MIDDLE].push == true && reelData[Reel_ID::RIGHT].push == true);
}

int Reel::GetSymbolFrame(int frame)
{
	int num = frame;

	/*if(frame >= 0 && frame <= 5)

	if (frame >= 6 && frame <= MAX_SYMBOL)
	{
		num = (22 - frame);
	}*/
	 
	num = (22 - frame);

	if (num < 0)
	{
		num += (int)reel.size();
	}
	if (num > 19)
	{
		num -= (int)reel.size();
	}

	return num;
}

bool Reel::HitSymbolCheck()
{
	if (hitSymbol == -1)
	{
		return false;
	}

	int symbol = hitSymbol;

	if (hitSymbol > 10)
	{
		symbol = 10;
	}

	bool hit[Reel_ID::ID_NUM];

	for (int i = 0; i < Reel_ID::ID_NUM; i++)
	{
		hit[i] = false;
	}

	for (const auto& itr : hitSymbolLines)
	{
		if (itr.first != symbol - 1)
		{
			continue;
		}

		for (int y = 0; y < Reel_ID::ID_NUM; y++)
		{
			int lineIndex = y;

			if (y < 1)
			{
				lineIndex = 1;
			}

			for (int x = 0; x < itr.second.size(); x++)
			{

				int num = itr.second[x][y];

				int num2 = reel[lineIndex][y];

				if (num == num2)
				{
					hit[y] = true;
					break;
				}

			}

		}

		if (hit[Reel_ID::LEFT] == true &&
			hit[Reel_ID::MIDDLE] == true &&
			hit[Reel_ID::RIGHT] == true)
		{
			return true;

		}

	}


	return false;
}
