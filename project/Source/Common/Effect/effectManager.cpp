#include "effectManager.h"
#include "effectBase.h"
#include <EffekseerForDXLib.h>

EffectManager::EffectManager()
{
	//ハンドルの初期化
	for (auto itr : effectData)
	{
		itr.second.resource = -1;
	}

}

EffectManager::~EffectManager()
{
	//ハンドルの初期化
	for (auto &itr : effectData)
	{
		DeleteEffekseerEffect(itr.second.resource);
	}
}

void EffectManager::Create2D(VECTOR3 pos, std::string id, VECTOR3* chasePos, float speed, float scale)
{

	Effect2D* ef = new Effect2D();

	ef->Create(pos, effectData[id].resource, chasePos, speed, VGet(scale, scale, scale));
	effect.emplace(id, ef);



	/*
	for (int i = 0; i < effect::EFFECT_MAX; i++)
	{
		if (effect[i] != nullptr)
			continue;

		effect[i] = new Effect2D();
		effect[i]->Create(pos, effectData[id].resource, chasePos, speed, VGet(scale, scale, scale));
		break;
	}
	*/
}

void EffectManager::Create3D(VECTOR3 pos, std::string id, VECTOR3* chasePos, float speed, float scale)
{

	Effect3D* ef = new Effect3D();

	ef->Create(pos, effectData[id].resource, chasePos, speed, VGet(scale, scale, scale));
	effect.emplace(id, ef);


	/*for (int i = 0; i < effect::EFFECT_MAX; i++)
	{
		if (effect[i] != nullptr)
			continue;

		effect[i] = new Effect3D();
		effect[i]->Create(pos, effectData[id].resource, chasePos, speed, VGet(scale, scale, scale));
		break;
	}*/
}

void EffectManager::CreateAfterEfect(VECTOR3 pos, std::string id,int startTime)
{

	/*OutputDebugStringA(("Create this=" + std::to_string((uintptr_t)this) + "\n").c_str());
	OutputDebugStringA(("Draw   this=" + std::to_string((uintptr_t)this) + " count=" + std::to_string(effect.size()) + "\n").c_str());

	OutputDebugStringA(("Create: " + id + " size=" + std::to_string(effect.size()) + "\n").c_str());*/


	if (effect.find(id) != effect.end())
	{
		OutputDebugStringA(("already exists: " + id + "\n").c_str());
		return;                            // 作らずに戻る
	}

	AfterEffect* fx = new AfterEffect();

	fx->CreateMovie(pos, effectData[id].resource, startTime);
	
	
	effect.emplace(id,fx);

	

}

void EffectManager::Update()
{

	if (effect.empty() == false)
	{
		for (auto itr = effect.begin(); itr != effect.end();)
		{
			if ((*itr).second->GetActive() == false)
			{
				(*itr).second->DestroyMe();
				itr = effect.erase(itr);
			}
			else
				itr++;
		}
	}



	//Effekseer更新
	UpdateEffekseer2D();
	UpdateEffekseer3D();
}

void EffectManager::Draw()
{
	
	for (auto& e: effect)
	{
		e.second->Draw();
	}

	//Effekseer描画
	DrawEffekseer2D();
	// DXライブラリのカメラとEffekseerのカメラを同期する。
	Effekseer_Sync3DSetting();
	//Effekseer描画
	DrawEffekseer3D();

	
}

void EffectManager::Draw3DEffect()
{
	// DXライブラリのカメラとEffekseerのカメラを同期する。
	Effekseer_Sync3DSetting();
	//Effekseer描画
	DrawEffekseer3D();
}

void EffectManager::LoadEffect(std::string fileName, std::string index)
{
	effect::EffectData _data;

	//std::string a = "data/effect/" + fileName;
	_data.resource = LoadEffekseerEffect(fileName.c_str());

	effectData.emplace(index, _data);
}

void EffectManager::LoadMovie(std::string fileName, std::string index)
{
	effect::EffectData data;

	std::string a = "data/video/" + fileName;
	SetMovieColorA8R8G8B8Flag(TRUE);
	data.resource = LoadGraph(a.c_str());
	SetMovieColorA8R8G8B8Flag(FALSE);


	effectData.emplace(index, data);

}

void EffectManager::Stop(std::string index)
{
	auto itr = effect.find(index);

	if (itr == effect.end())
	{
		return;
	}

	itr->second->Stop();
}

void EffectManager::Loop(std::string index)
{
	auto itr = effect.find(index);

	if (itr == effect.end())
	{
		return;
	}

	itr->second->Loop();
}

void EffectManager::Loop(std::string index, int startTime, int endTime)
{
	auto itr = effect.find(index);

	if (itr == effect.end())
	{
		return;
	}

	itr->second->Loop(startTime, endTime);
}

void EffectManager::SetTime(std::string index, int setTime)
{
	auto itr = effect.find(index);

	if (itr == effect.end())
	{
		return;
	}

	itr->second->SetTime(setTime);
}

void EffectManager::Delete(std::string index)
{
	auto itr = effect.find(index);

	if (itr == effect.end())
	{
		return;
	}

	itr->second->Delete();
}
