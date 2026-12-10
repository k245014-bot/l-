#pragma once
#include "../Object/object2D.h"
#include <map>

class VideoManager :public Object2D
{
public:
	VideoManager();
	~VideoManager();
	void Update()override;
	void Draw()override;

	void Play();
	void Stop();

	bool IsPlay() { return GetMovieTotalFrameToGraph(data.hImage) == TRUE; }
	void Load(const int& _fileID);
	void Delete();
	void Loop();
	void Loop(const int& startTime, const int& endTime);
	void Set(const int& setTime);

private:

	struct Video_Data
	{
		bool active;
		VECTOR3 position;
		int hImage;
	};

	std::map<int, Video_Data> videoData;

	Video_Data data;
};
