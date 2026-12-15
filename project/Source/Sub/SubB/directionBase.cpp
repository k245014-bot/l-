#include "directionBase.h"
#include "../../Common/Effect/effectManager.h"
#include "../../main/mainControl.h"

DirectionBase::DirectionBase()
{
	effect = FindGameObject<EffectManager>();
	mainData = FindGameObject<MainControl>();

	frame = 0;
	active = false;
}

DirectionBase::~DirectionBase()
{
}

void DirectionBase::PlayEffect2D(int id, VECTOR3 pos)
{
}

void DirectionBase::PlayEffect3D(int id, VECTOR3 pos)
{
}
