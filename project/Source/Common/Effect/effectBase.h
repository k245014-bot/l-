#pragma once
#include "../Object/objectBase.h"


class EffectBase :public ObjectBase
{
public:
	EffectBase();
	virtual ~EffectBase();
	virtual void Update()override {};
	virtual void Draw()override {};

	virtual void Create(VECTOR3 pos,int handle,VECTOR3* chasePos,float speed,VECTOR3 scale) = 0;

	virtual void Stop() {};
	virtual void Loop() {};
	virtual void Loop(int startTime, int endTime) {};
	virtual void SetTime(int setTime) {};
	virtual void SetPosition(VECTOR3 in_pos);
	virtual bool GetActive() { return effect.active; }

	void Delete() { effect.active = false; }
	

protected:

	struct EffectData
	{
		VECTOR3 pos;
		VECTOR3* chasePos;
		VECTOR3 scale;
		int handle;
		int time;
		bool active;
		float speed;
		int playHandle;
	};

	EffectData effect;
};

class Effect2D :public EffectBase
{
public:
	Effect2D();
	~Effect2D();
	void Update()override;

	void Create(VECTOR3 pos, int handle, VECTOR3* chasePos, float speed, VECTOR3 scale)override;

private:



};

class Effect3D :public EffectBase
{
public:
	Effect3D();
	~Effect3D();
	void Update()override;

	void Create(VECTOR3 pos, int handle, VECTOR3* chasePos, float speed, VECTOR3 scale)override;

private:

	

};

class VideoManager;

class AfterEffect :public EffectBase
{
public:
	AfterEffect();
	~AfterEffect();
	void Update()override;
	void Draw()override;

	void Create(VECTOR3 pos, int handle, VECTOR3* chasePos, float speed, VECTOR3 scale)override {};

	void CreateMovie(VECTOR3 in_pos,int in_handle,int startTime);

	void ReStart();
	void Stop()override;
	void Loop()override;
	void Loop(int startTime, int endTime)override;
	void SetTime(int setTime)override;

private:

	VideoManager* video;
};