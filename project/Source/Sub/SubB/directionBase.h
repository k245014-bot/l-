#pragma once
#include "../../Common/Object/objectBase.h"

class DirectionBase : public ObjectBase
{
public:
	DirectionBase();
	~DirectionBase();
	void Update()override;
	void Draw()override;

private:

};
