#include "Timer.h"
#include <profileapi.h>

void Timer::Init(int fps)
{
	QueryPerformanceFrequency(&timerFreq);
	QueryPerformanceCounter(&timeNow);
	QueryPerformanceCounter(&timePrevious);

	requestedFPS = fps;

	intervalsPerFrame = (float)(timerFreq.QuadPart / requestedFPS);
}

int Timer::FramesToUpdate()
{
	int framesToUpdate = 0;
	QueryPerformanceCounter(&timeNow);

	intervalsSinceLastUpdate = (float)timeNow.QuadPart - (float)timePrevious.QuadPart;

	framesToUpdate = (int)(intervalsSinceLastUpdate / intervalsPerFrame);

	if (framesToUpdate != 0) {
		QueryPerformanceCounter(&timePrevious);
	}

	return framesToUpdate;
}

void Timer::SetFPS(int fps)
{
	if (fps > 0) {
		requestedFPS = fps;
		intervalsPerFrame = static_cast<float>(timerFreq.QuadPart) / requestedFPS;
	}
}