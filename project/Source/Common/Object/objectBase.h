#pragma once
#include "../../../Library/GameObject.h"

class ObjectBase: public GameObject
{
public:
	ObjectBase();
	~ObjectBase();
	virtual void Update()override {};
	virtual void Draw()override {};

	inline void SetResourceKeep(const bool& resource) { resourceKeep = resource; }

protected:
	bool resourceKeep;
	MATRIX MGetRotXYZ(const VECTOR3& rotation)
	{
		MATRIX rotX = MGetRotX(rotation.x);
		MATRIX rotY = MGetRotY(rotation.y);
		MATRIX rotZ = MGetRotZ(rotation.z);

		// âÒì]Ççáê¨
		return MMult(MMult(rotX, rotY), rotZ);
	}

};

