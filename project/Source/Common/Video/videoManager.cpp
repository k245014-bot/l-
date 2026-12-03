#include "videoManager.h"

VideoManager::VideoManager()
{
}

VideoManager::~VideoManager()
{
}

void VideoManager::Update()
{
}

void VideoManager::Draw()
{
	DrawGraph(position.x, position.y,data.hImage, true);
}

void VideoManager::Play()
{
	PlayMovieToGraph(data.hImage, DX_MOVIEPLAYTYPE_NORMAL);


	data.active = true;
}

void VideoManager::Stop()
{

	PauseMovieToGraph(data.hImage);

	data.active = true;
}

void VideoManager::Delete()
{
	data.active = false;
	PauseMovieToGraph(data.hImage);
}

void VideoManager::Load(const int& _fileID)
{
	data.hImage = _fileID;

	data.active = true;
}

void VideoManager::Loop()
{
	if (GetMovieStateToGraph(data.hImage) == false)
	{
		SeekMovieToGraph(data.hImage, 0);
		PlayMovieToGraph(data.hImage);
	}

}

void VideoManager::Loop(const int& startTime, const int& endTime)
{
	if (GetMovieStateToGraph(data.hImage) == false)
	{
		PlayMovieToGraph(data.hImage);
		SeekMovieToGraph(data.hImage, startTime);
	}

	if (TellMovieToGraph(data.hImage) >= endTime)
	{
		SeekMovieToGraph(data.hImage, startTime);
	}

	data.active = true;
}
