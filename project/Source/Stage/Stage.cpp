#include "Stage.h"
#include "Wall/Wall.h"

Stage::Stage()
{
	wall = new Wall(VECTOR3(0, 0, 800.0f));
	hModel = MV1LoadModel("data/model/stage/ground/ground.mv1");
	data.scale = VECTOR3(60.0f, 60.0f, 60.0f);

	//skyModel = MV1LoadModel("data/model/sky/Stage00_sky.mv1");
	wallModel = MV1LoadModel("data/model/stage/Wall/Wall1.mv1");

	wallPosition = VZero;

	tree = LoadGraph("data/texture/ki8_1.png");
}

Stage::~Stage()
{
}

void Stage::Update()
{
}

void Stage::Draw()
{

}

void Stage::ObjectDraw()
{
	Object3D::ObjectDraw();
	/*if (skyModel > 0)
	{
		MV1SetMatrix(skyModel, Matrix());
		MV1DrawModel(skyModel);
	}*/

	wall->ObjectDraw();

	DrawBillboard3D(VECTOR3(0, 300.0f, -6000.0f), 0.5f, 0.5f, 600.0f, 0.0f, tree, true);
}
