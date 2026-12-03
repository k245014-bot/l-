#pragma once
#include "../Object/objectBase.h"
#include "../Input/inputManager.h"

class Camera;
class InputManager;
class Mao;

class CameraEditor:public ObjectBase
{
public:
	CameraEditor();
	~CameraEditor();

	void Update()override;
	void Draw()override;

private:
	Camera* camera;
	InputManager* input;
	Mao* mao;

	void ImGuiDraw();
	//ƒJƒƒ‰‚Ì‘€ì
	void CameraControl();
	struct data
	{
		VECTOR3 pos;
		VECTOR3 rot;
		data()
		{
			pos = VECTOR3(0, 0, 0);
			rot = VECTOR3(0, 0, 0);
		}
	};
	data cameraCopyData;
	data maoCopyData;
};