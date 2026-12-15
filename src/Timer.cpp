#include "Timer.h"
#include "raylib.h"

Timer::Timer(float time) : waitTime{ time }, startTime{ 0.0f }, timing{ false } {}

void Timer::start()
{
	timing = true;
	startTime = GetTime();
}

void Timer::updateTime() {
	if ((GetTime() - startTime) >= waitTime) { timing = false; }
}
