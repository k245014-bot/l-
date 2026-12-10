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
	void Create2D(VECTOR3 pos, std::string id, VECTOR3* chasePos, float speed, float scale);
	void Create3D(VECTOR3 pos, std::string id, VECTOR3* chasePos, float speed, float scale);
	void CreateAfterEfect(VECTOR3 pos, std::string id, int startTime = 0);
	void Update()override;
	void Draw()override;

	void Draw3DEffect();

	void LoadEffect(std::string fileName, std::string index);
	void LoadMovie(std::string fileName,  std::string index);

	void Stop(std::string index);
	void Loop(std::string index);
	void Loop(std::string index, int startTime, int endTime);
	void SetTime(std::string index,int setTime);
	void Delete(std::string index);

private:
	
	std::map<std::string,effect::EffectData> effectData;
	std::map<std::string,EffectBase*> effect;
	
	//std::vector<EffectBase*> effect;



};

