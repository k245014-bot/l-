#pragma once
#include "../SubB/directionBase.h"

class ImageSynthesis;

class ReelScroll : public DirectionBase
{
public:
	ReelScroll();
	~ReelScroll();
	void Update()override;
	void Draw()override;

private:

	VECTOR2 position;
	int imageW;	//テクスチャの横幅を取得
	int	imageH;	//テクスチャの縦幅を取得

	std::map<int, int> symbolHandle;

	ImageSynthesis* is;

	int symbolListImage[3];


	int reelHandle;

	int reelW;
	int reelH;

};

