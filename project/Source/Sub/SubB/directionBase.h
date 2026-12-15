#pragma once
#include "../../Common/Object/objectBase.h"
#include <map>

class EffectManager;
class MainControl;

class DirectionBase : public ObjectBase
{
public:
	DirectionBase();
	virtual ~DirectionBase();
    virtual void Update()override {};
    void Draw()override {};

protected:

    //// 派生クラスが実装する中身
    //virtual void OnPlay() = 0;
    //virtual void OnUpdate() {}
    //virtual void OnStop() {}
    //virtual void OnDraw() {}

    // エフェクト呼び出しのヘルパー(マネージャーを使うだけ)
    void PlayEffect2D(int id, VECTOR3 pos);
    void PlayEffect3D(int id, VECTOR3 pos);

    int  frame;     // 経過フレーム(タイムライン用)
    bool active;    //そのエフェクトが有効か

    EffectManager* effect;
    MainControl* mainData;
};
