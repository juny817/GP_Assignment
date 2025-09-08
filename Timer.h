#pragma once
#include <Windows.h>

class Timer
{
public:
	void Init(int fps);
	int FramesToUpdate();
	void SetFPS(int fps);
private:
	LARGE_INTEGER timerFreq;
	LARGE_INTEGER timeNow;
	LARGE_INTEGER timePrevious;
	int requestedFPS;
	float intervalsPerFrame;
	float intervalsSinceLastUpdate;

};