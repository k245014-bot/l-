#include "effectBase.h"
#include <EffekseerForDXLib.h>
#include "../Video/videoManager.h"

EffectBase::EffectBase()
{
}

EffectBase::~EffectBase()
{
}


void EffectBase::SetPosition(VECTOR3 in_pos)
{
	SetPosPlayingEffekseer3DEffect(effect.playHandle, in_pos.x, in_pos.y, in_pos.z);
}

Effect3D::Effect3D()
{
}

Effect3D::~Effect3D()
{
}

void Effect3D::Update()
{
	if (effect.active == false)
	{
		return;
	}

	if (effect.chasePos == nullptr)
	{
		SetPosPlayingEffekseer3DEffect(effect.playHandle, effect.pos.x, effect.pos.y, effect.pos.z);
	}
	else
	{
		SetPosPlayingEffekseer3DEffect(effect.playHandle, effect.chasePos->x, effect.chasePos->y, effect.chasePos->z);
	}

	//Ä¶‘¬“x‚ð•Ï‚¦‚é
	SetSpeedPlayingEffekseer3DEffect(effect.playHandle, effect.speed);

	//‘å‚«‚³‚ð•Ï‚¦‚é
	SetScalePlayingEffekseer3DEffect(effect.playHandle, effect.scale.x, effect.scale.y, effect.scale.z);

}

void Effect3D::Create(VECTOR3 pos, int handle, VECTOR3* chasePos, float speed, VECTOR3 scale)
{
	if (effect.active == true)
	{
		return;
	}

	effect.pos = pos;
	effect.chasePos = chasePos;
	effect.scale = scale;
	effect.handle = handle;
	effect.speed = speed;
	effect.playHandle = PlayEffekseer3DEffect(effect.handle);
	SetPosPlayingEffekseer3DEffect(effect.playHandle, effect.pos.x, effect.pos.y, effect.pos.z);
	effect.active = true;
}


Effect2D::Effect2D()
{
}

Effect2D::~Effect2D()
{
}

void Effect2D::Update()
{
	if (effect.active == false)
	{
		return;
	}

	if (effect.chasePos == nullptr)
	{
		SetPosPlayingEffekseer2DEffect(effect.playHandle, effect.pos.x, effect.pos.y, effect.pos.z);
	}
	else
	{
		SetPosPlayingEffekseer2DEffect(effect.playHandle, effect.chasePos->x, effect.chasePos->y, effect.chasePos->z);
	}

	//Ä¶‘¬“x‚ð•Ï‚¦‚é
	SetSpeedPlayingEffekseer2DEffect(effect.playHandle, effect.speed);

	//‘å‚«‚³‚ð•Ï‚¦‚é
	SetScalePlayingEffekseer2DEffect(effect.playHandle, effect.scale.x, effect.scale.y, effect.scale.z);
}

void Effect2D::Create(VECTOR3 pos, int handle, VECTOR3* chasePos, float speed, VECTOR3 scale)
{
	if (effect.active == true)
	{
		return;
	}

	effect.pos = VECTOR3(pos.x, pos.y, 0);
	effect.scale = VECTOR3(pos.x, pos.y, 0);
	effect.chasePos = chasePos;
	effect.scale = VECTOR3(scale.x, scale.y, 0);
	effect.handle = handle;
	effect.speed = speed;
	effect.playHandle = PlayEffekseer2DEffect(effect.handle);
	effect.active = true;
}


AfterEffect::AfterEffect()
{
	video = new VideoManager();
}

AfterEffect::~AfterEffect()
{
	delete video;
}

void AfterEffect::Update()
{
}

void AfterEffect::Draw()
{
	video->Draw();
}

void AfterEffect::CreateMovie(VECTOR3 in_pos, int in_handle, int startTime)
{
	OutputDebugStringA(("CreateMovie active=" + std::to_string(effect.active) + " handle=" + std::to_string(in_handle) + "\n").c_str());

	if (effect.active == true)
	{
		return;
	}

	effect.pos = VECTOR3(in_pos.x, in_pos.y, 0);
	effect.handle = in_handle;
	video->Load(in_handle);
	video->SetPosition(VECTOR2(in_pos.x, in_pos.y));
	video->Set(startTime);
	video->Play();

	effect.active = true;
}

void AfterEffect::Stop()
{
	
	video->Stop();
}

void AfterEffect::Loop()
{
	video->Loop();
}

void AfterEffect::Loop(int startTime, int endTime)
{
	video->Loop(startTime, endTime);
}

void AfterEffect::SetTime(int setTime)
{
	video->Set(setTime);
}

void AfterEffect::ReStart()
{
	video->Play();
}


