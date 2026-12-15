#pragma once
class Timer
{
private:
	float startTime;
	float waitTime;
	bool timing;
public:
	Timer(float time);

	void start();
	void updateTime();

	bool isStopped() { return !timing; }
};

