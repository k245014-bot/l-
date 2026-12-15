#include "mainControl.h"
#include "reel.h"
#include "flagLottery.h"
#include "creditMedal.h"
#include "time.h"
#include "../../ImGui/imgui.h"


extern "C"
{
	int GetSlotButtons();

    // AT管理
    void ATStart();
    int ATGameEnd();
    void ATAddGame(int game);
    int ATGetGame();
    int ATBattleStep(int role);
    int ATGetBattleResult();
    int ATGetState();

    // 魔魂管理
    int MakonLottery(int role);
    int GetMakon();
    void ResetMakon();


}

MainControl::MainControl()
{
	
	reel = new Reel(this);
	flag = new FlagLottery;
	medal = new CreditMedal;
	count = 0;
	state = Main_State::STAY;
	betSkip = false;
	battleMode = false;
	waitTime = 0;

	// 魔魂初期化
	ResetMakon();

	// AT開始
	ATStart();

	for (int i = 0; i < Input_ID::NUM; i++)
	{
		input[i].active = false;
		input[i].rock = false;
		input[i].setKey = -1;
	}

	orderIndex[PressOrder::MLR][0] = 2;
	orderIndex[PressOrder::MLR][1] = 1;
	orderIndex[PressOrder::MLR][2] = 3;

	orderIndex[PressOrder::MRL][0] = 3;
	orderIndex[PressOrder::MRL][1] = 1;
	orderIndex[PressOrder::MRL][2] = 2;

	orderIndex[PressOrder::RLM][0] = 2;
	orderIndex[PressOrder::RLM][1] = 3;
	orderIndex[PressOrder::RLM][2] = 1;

	orderIndex[PressOrder::RML][0] = 3;
	orderIndex[PressOrder::RML][1] = 2;
	orderIndex[PressOrder::RML][2] = 1;

	SetDrawOrder(5);
}

MainControl::~MainControl()
{
	delete reel;
	delete flag;
	delete medal;
}

void MainControl::Update()
{

	//SetInput(Input_ID::BET, KEY_INPUT_X);
	//SetInput(Input_ID::LEVER, KEY_INPUT_SPACE);
	//SetInput(Input_ID::LEFT, KEY_INPUT_LEFT);
	//SetInput(Input_ID::MIDDLE, KEY_INPUT_DOWN);
	//SetInput(Input_ID::RIGHT, KEY_INPUT_RIGHT);

	int buttons = GetSlotButtons();

	for (int i = 0; i < Input_ID::NUM; i++)
	{
		input[i].active = false;
	}

	if (input[Input_ID::BET].rock == false &&(buttons & 1))
	{
		input[Input_ID::BET].active = true;
	}

	if (input[Input_ID::LEVER].rock == false &&(buttons & 2))
	{
		input[Input_ID::LEVER].active = true;
	}

	if (input[Input_ID::LEFT].rock == false &&(buttons & 4))
	{
		input[Input_ID::LEFT].active = true;
	}

	if (input[Input_ID::MIDDLE].rock == false &&(buttons & 8))
	{
		input[Input_ID::MIDDLE].active = true;
	}

	if (input[Input_ID::RIGHT].rock == false &&(buttons & 16))
	{
		input[Input_ID::RIGHT].active = true;
	}

	switch (state)
	{
	case Main_State::STAY:


		input[Input_ID::LEVER].rock = true;
		input[Input_ID::LEFT].rock = true;
		input[Input_ID::MIDDLE].rock = true;
		input[Input_ID::RIGHT].rock = true;

		if (input[Input_ID::BET].active == true ||
			betSkip == true)
		{
			//レバーを押せるようにする
			input[Input_ID::LEVER].rock = false;
			//ベットボタンを押せないようにロックする
			input[Input_ID::BET].rock = true;

			state = Main_State::START;

		}

		break;
	case Main_State::START:

		StartUpdate();

		break;
	case Main_State::WAIT:
		WaitUpdate();

		break;
	case Main_State::SPEEN:
		SpeenUpdate();

		break;
	case Main_State::RESULT:
		ResultUpdate();

		break;
	case Main_State::RESET:
		ResetUpdate();
		break;

	case Main_State::AT_BATTLE:
		BattleUpdate();
		break;

	case Main_State::AT_END:
		EndUpdate();
		break;
	}
}

void MainControl::Draw()
{
	DrawFormatString(600, 80, GetColor(255, 255, 255), "BONUS 残りG数 : %d", ATGetGame());
	DrawFormatString(600, 110,GetColor(255, 255, 255),"残機 : %d",GetMakon());
	if (state == Main_State::AT_BATTLE)
	{
		DrawFormatString(600, 130,GetColor(255, 255, 0),"BATTLE");
	}

	//----------------------------強制役---------------------------------
	if (forcedSymbol >= 0)
	{
		DrawFormatString(600, 50,GetColor(255, 255, 0),"強制役予約 : ID %d",forcedSymbol);
	}
	else
	{
		DrawString(600, 50,"強制役予約 : なし",GetColor(255, 255, 255));
	}
	//-------------------------------------------------------------------

	int battleResult = ATGetBattleResult();

	if (battleResult == 1)
	{
		DrawString(600, 150, "BATTLE WIN!!",
			GetColor(0, 255, 0));
	}
	else if (battleResult == 0)
	{
		DrawString(600, 150, "BATTLE LOSE...",
			GetColor(255, 0, 0));
	}
	// AT終了
	if (state == Main_State::AT_END)
	{
		DrawFormatString(600, 180, GetColor(255, 0, 0), "END");
	}

	//-----------------------------------------------------------------
	// ImGuiのスタイル設定
	ImGuiStyle& style = ImGui::GetStyle();

	style.WindowPadding = ImVec2(15, 15);
	style.FramePadding = ImVec2(10, 8);
	style.ItemSpacing = ImVec2(10, 10);

	style.WindowBorderSize = 2.0f;
	style.FrameBorderSize = 2.0f;

	style.WindowRounding = 8.0f;
	style.FrameRounding = 5.0f;

	ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_FirstUseEver);

	// 強制役設定ウィンドウ
	if (ImGui::Begin(u8"強制役設定"))
	{
		const char* symbolNames[] =
		{
			u8"通常抽選",
			u8"ハズレ",
			u8"ベルA",
			u8"ベルB",
			u8"ベルC",
			u8"ベルD",
			u8"リプレイA",
			u8"リプレイB",
			u8"リプレイC",
			u8"リプレイD",
			u8"スイカ",
			u8"弱チェリーA",
			u8"弱チェリーB",
			u8"強チェリーA",
			u8"強チェリーB",
			u8"チャンス目",
			u8"チャンスリプレイ",
			u8"押し順ベルA",
			u8"押し順ベルB",
			u8"押し順ベルC",
			u8"押し順ベルD"
		};

		// -1～19を、コンボボックス用の0～20に変換
		int selectedSymbol = forcedSymbol + 1;

		if (ImGui::Combo(
			u8"強制役設定",
			&selectedSymbol,
			symbolNames,
			IM_ARRAYSIZE(symbolNames)))
		{
			forcedSymbol = selectedSymbol - 1;
		}

		if (forcedSymbol == -1)
		{
			ImGui::Text(u8"現在：通常抽選");
		}
		else
		{
			ImGui::Text(u8"次回強制役：%s",
				symbolNames[forcedSymbol + 1]);
		}
	}
	ImGui::End();
	//-----------------------------------------------------------------
}

int MainControl::CorrectPressOrder(int order, int index)
{
	return orderIndex[order][index];
}

bool MainControl::GetAllPush()
{
	return (input[Input_ID::LEFT].active == true &&
			input[Input_ID::MIDDLE].active == true &&
			input[Input_ID::RIGHT].active == true);
}

bool MainControl::GetDontPush()
{
	return (input[Input_ID::LEFT].active == false&&
		input[Input_ID::MIDDLE].active == false &&
		input[Input_ID::RIGHT].active == false);
}

bool MainControl::CheckState(int id)
{
	return (state == id);
}

void MainControl::ResultCheck()
{
	state = Main_State::RESULT;
}

void MainControl::ResetCheck()
{
	state = Main_State::RESET;
}

void MainControl::SymbolAligned()
{
	medal->PayMedal(flag->GetPayMedal(flag->GetSymbol()));

}

void MainControl::StartUpdate()
{
	if (input[Input_ID::LEVER].active == true)
	{
		//ベットボタンを押せないようにロック
		input[Input_ID::BET].rock = true;

		betSkip = false;

		//メダルを投入
		//リプレイの場合は無視
		bool isReplay =
			flag->GetPrevHit(FlagLottery::REPLAYA) ||
			flag->GetPrevHit(FlagLottery::REPLAYB) ||
			flag->GetPrevHit(FlagLottery::REPLAYC) ||
			flag->GetPrevHit(FlagLottery::REPLAYD);
		if (!isReplay)
		{
			medal->BetMedal(BET_MAX);
		}


		//前の乱数をリセット

		//小役抽選
		if (!flag->GetHit())
		{
			//強制役が指定されている場合
			if (forcedSymbol >= 0)
			{
				flag->SetForcedSymbol(forcedSymbol);
				forcedSymbol = -1;
			}
			else
			{
				//通常抽選
				flag->SetRand();
			}

			//成立した小役IDを取得
			int symbol = flag->GetSymbol();

			//魔魂抽選
			int result = MakonLottery(symbol);

			if (result == 1)
			{
				//魔魂獲得
			}
		}

		//回転数のカウントを増やす
		count++;

		

		//ステートをウェイトに移行
		state = Main_State::WAIT;

		input[Input_ID::LEVER].rock = true;
	}
}

void MainControl::WaitUpdate()
{
	/*waitTime += Time::DeltaTime();
	float rate = waitTime / WAIT_MAX;

	if (rate < 1.0f)
	{
		return;
	}*/

	input[Input_ID::LEFT].rock = false;
	input[Input_ID::MIDDLE].rock = false;
	input[Input_ID::RIGHT].rock = false;


	state = Main_State::SPEEN;
}

void MainControl::SpeenUpdate()
{

	reel->SetPush(0, input[Input_ID::LEFT].active);
	reel->SetPush(1, input[Input_ID::MIDDLE].active);
	reel->SetPush(2, input[Input_ID::RIGHT].active);

	int s = flag->GetSymbol();

	reel->SetSymbol(s);
}

void MainControl::ResultUpdate()
{
	input[Input_ID::BET].active = false;
	input[Input_ID::LEVER].active = false;
	input[Input_ID::BET].rock = false;
}

void MainControl::ResetUpdate()
{
	// 成立役IDを保存
	// SymbolResetより先に取得する
	int symbol = flag->GetSymbol();

	flag->SymbolReset();

	for (int i = 0; i < Input_ID::NUM; i++)
	{
		input[i].active = false;
	}

	if (battleMode)
	{
		int result = ATBattleStep(symbol);

		if (result == 0)
		{
			// AT終了
			battleMode = false;
			state = AT_END;
		}
		else if (result == 1)
		{
			// 敗北・魔魂が残っているので次のバトル
			state = AT_BATTLE;
		}
		else if (result == 2)
		{
			// 勝利したので即座にATへ復帰
			battleMode = false;
			state = STAY;

			// BET入力を許可
			input[BET].rock = false;
		}

		return;
	}

	// ASM側でATゲーム数を1減らす
	int result = ATGameEnd();

	if (result == 1)
	{
		if (GetMakon() > 0)
		{
			battleMode = true;
			state = AT_BATTLE;
		}
		else
		{
			// 魔魂がない場合はAT終了
			battleMode = false;
			state = AT_END;
		}
	}
	else
	{
		// まだゲーム数が残っている
		state = Main_State::STAY;
	}
	//state = Main_State::STAY;
}

//バトルの処理
void MainControl::BattleUpdate()
{
	// BETは使用しない
	input[Input_ID::BET].rock = true;

	// レバーだけ入力可能
	input[Input_ID::LEVER].rock = false;

	// リール停止ボタンはロック
	input[Input_ID::LEFT].rock = true;
	input[Input_ID::MIDDLE].rock = true;
	input[Input_ID::RIGHT].rock = true;

	// レバーが押されたら通常の回転処理へ
	if (input[Input_ID::LEVER].active == true)
	{
		state = Main_State::START;

		// 同じフレームでレバー処理を行う
		StartUpdate();
	}
}


void MainControl::EndUpdate()
{
	// AT終了後は入力を受け付けない
	for (int i = 0; i < Input_ID::NUM; i++)
	{
		input[i].active = false;
		input[i].rock = true;
	}
}

void MainControl::SetInput(int index, int key)
{
	if (input[index].rock == true)
	{
		return;
	}

	input[index].active = CheckHitKey(key);
}
//void MainControl::SetInput(int index, int key)
//{
//	if (input[index].rock == true)
//	{
//		return;
//	}
//
//
//	input[index].active = CheckHitKey(key);
//
//}

bool MainControl::GetInputActive(int index)
{
	if (index < 0 || index >= Input_ID::NUM)
	{
		return false;
	}

	return input[index].active;
}

bool MainControl::GetInputRock(int index)
{
	if (index < 0 || index >= Input_ID::NUM)
	{
		return false;
	}

	return input[index].rock;
}