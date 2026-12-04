#pragma once
#include "../Object/objectBase.h"
#include "../Effect/effectBase.h"
#include <vector>
#include <map>
#include <string>

namespace effect
{
	static const int EFFECT_MAX = 1000;

	struct EffectData
	{
		VECTOR3 position;	//座標
		int resource;		//ハンドル
		float speed;		//速度

	};
}

class EffectManager :public ObjectBase
{
public:
	EffectManager();
	~EffectManager();
	void Create2D(VECTOR3 pos, int id, VECTOR3* chasePos, float speed, float scale);
	void Create3D(VECTOR3 pos, int id, VECTOR3* chasePos, float speed, float scale);
	void CreateAfterEfect(VECTOR3 pos, int id, bool loop = false);
	void Update()override;
	void Draw()override;

	void Draw3DEffect();

	void LoadEffect(std::string fileName,int index);
	void LoadMovie(std::string fileName, int index);
	void Loop(int index);
	void Loop(int index, int startTime, int endTime);

private:
	
	std::map<int,effect::EffectData> effectData;
	std::map<int,EffectBase*> effect;
	
	//std::vector<EffectBase*> effect;



};

