#pragma once
#include "../../SubB/directionBase.h"

namespace
{
	static const VECTOR3 LEFT_NAVI_POSITION = VECTOR3(183.0f, 400.0f, 0.0f);
	static const VECTOR3 CENTER_NAVI_POSITION = VECTOR3(353.0f, 400.0f, 0.0f);
	static const VECTOR3 RIGHT_NAVI_POSITION = VECTOR3(523.0f, 400.0f, 0.0f);
};

class BellOrder : public DirectionBase
{
public:
	BellOrder();
	~BellOrder();
	void Update()override;

	void NaviSet_213();

	void NaviScucees();

private:

	enum NAVI
	{
		FIRST_STANDBY,
		FIRST_PUSHED,
		SECOND_STANDBY,
		SECOND_PUSHED,
		THIRD_STANDBY,
		THIRD_PUSHED,
	};

	enum Navi_State
	{
		STADBY=0,
		FIRST_
	};

	bool hit[3];

};
