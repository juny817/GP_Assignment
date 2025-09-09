#include "Timer.h"
#include <profileapi.h>

void Timer::Init(int fps)
{
	QueryPerformanceFrequency(&timerFreq);
	QueryPerformanceCounter(&timeNow);
	QueryPerformanceCounter(&timePrevious);

	requestedFPS = fps;

	intervalsPerFrame = (double)(timerFreq.QuadPart / requestedFPS);
}

int Timer::FramesToUpdate()
{
	int framesToUpdate = 0;
	QueryPerformanceCounter(&timeNow);

	intervalsSinceLastUpdate = (double)timeNow.QuadPart - (double)timePrevious.QuadPart;

	framesToUpdate = (int)(intervalsSinceLastUpdate / intervalsPerFrame);
	deltaTime = (timeNow.QuadPart - timePrevious.QuadPart) / (double)timerFreq.QuadPart;
	if (framesToUpdate != 0) {
		QueryPerformanceCounter(&timePrevious);
	}

	return framesToUpdate;
}

void Timer::SetFPS(int fps)
{
	if (fps > 0) {
		requestedFPS = fps;
		intervalsPerFrame = static_cast<double>(timerFreq.QuadPart) / requestedFPS;
	}
}


float Timer::GetDeltaTime()
{
	return deltaTime;
}