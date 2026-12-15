#pragma once
#include "../Common/Object/objectBase.h"

namespace
{
	//static const int MAX_RAND = 0xFFFF;
	static const int BET_MAX = 3;
	static const int WAIT_MAX = 4.1f;
}

class FlagLottery;
class CreditMedal;
class Reel;

class MainControl :public ObjectBase
{
public:
	MainControl();
	~MainControl();
	void Update()override;
	void Draw()override;

	enum  Main_State
	{
		STAY,
		START,
		WAIT,
		SPEEN,
		RESULT,
		RESET,

		AT_BATTLE,
		AT_END
	};

	enum Input_ID
	{
		NONE=0,
		BET,
		LEVER,
		LEFT,
		MIDDLE,
		RIGHT,

		NUM
	};

	enum PressOrder
	{
		MLR = 0,//中、左、右
		MRL = 1,//中、右、左
		RLM = 2,//右、左、中
		RML = 3,//右、中、左

		ORDER_NUM
	};

	FlagLottery* GetFlagData() { return flag; }
	Reel* GetReelData() { return reel; }
	Main_State GetState() { return state; }
	int CorrectPressOrder(int order, int index);
	bool GetAllPush();
	bool GetDontPush();

	bool CheckState(int id);
	void ResultCheck();
	void ResetCheck();

	//小役が揃う
	void SymbolAligned();

	bool GetInputActive(int index);
	bool GetInputRock(int index);
private:

	struct Input_Data
	{
		int setKey;
		bool active;
		bool rock;
	};

	FlagLottery* flag;
	CreditMedal* medal;
	Reel* reel;

	int count;
	Main_State state;

	bool betSkip;

	// true = バトル中
	// false = 通常AT中
	bool battleMode;

	Input_Data input[Input_ID::NUM];
	float waitTime;

	int orderIndex[PressOrder::ORDER_NUM][3];
	

	void StartUpdate();
	void SpeenUpdate();
	void WaitUpdate();
	void ResultUpdate();
	void ResetUpdate();

	void BattleUpdate();
	void EndUpdate();

	void SetInput(int index,int key);

	//---------強制役----------
	int forcedSymbol = -1;
	//-------------------------

	int myMedal;
};
