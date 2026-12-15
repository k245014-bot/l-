#pragma once
#include "../../SubB/directionBase.h"

namespace
{
	static const VECTOR3 LEFT_NAVI_POSITION = VECTOR3(183.0f, 400.0f, 0.0f);
	static const VECTOR3 CENTER_NAVI_POSITION = VECTOR3(353.0f, 400.0f, 0.0f);
	static const VECTOR3 RIGHT_NAVI_POSITION = VECTOR3(523.0f, 400.0f, 0.0f);

	static const char* STANDBY_ID[3] = { "FIRST_NAVI_STANDBY", "SECOND_NAVI_STANDBY", "THIRD_NAVI_STANDBY" };
	static const char* DELETE_ID[3] = { "FIRST_NAVI_DELETE",  "SECOND_NAVI_DELETE",  "THIRD_NAVI_DELETE" };
	static const int   START_TIME[3] = { 0, 175, 150 }; // 順位1,2,3（仮置き1）
};

class BellOrder : public DirectionBase
{
public:
	BellOrder();
	~BellOrder();
	void Update()override;

	void NaviSet_213();

	void NaviScucees();

	// 各リールの順位(1〜3)
	void NaviSet(int left, int center, int right); 

	// 0=左 1=中 2=右、リール停止時に呼ぶ
	void OnReelStop(int reel);                     

private:

	enum NAVI
	{
		FIRST_STANDBY,
		FIRST_SCUCEES,
		SECOND_STANDBY,
		SECOND_SCUCEES,
		THIRD_STANDBY,
		THIRD_SCUCEES,
	};

	enum Navi_State
	{
		STADBY=0,
		FIRST_PUSH,
		SECOND_PUSH,
		THIRD_PUSH,
	};

	bool hit[3];

	Navi_State state;

	void HighlightNext();
	int order[3];      // 位置(0左1中2右) -> 順位
	int pushedCount;   // 正しく止めた数

};
