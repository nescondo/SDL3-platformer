#pragma once

class Timer
{
	float length, time;
	bool timeout;

public:
	Timer(float length) : length(length), time(), timeout(false) // (float length) : length(length) -> initializes our length member variable
	{

	}

	bool step(float deltaTime)
	{
		time += deltaTime;
		if (time >= length)
		{
			time -= length; // do not reset time to 0, this allows us to always account for the remaining time over the length - granting us the time left off when we trigger the conditional
			timeout = true;
			return true;
		}
		return false;
	}

	bool isTimeout() const { return timeout; }
	float getTimeout() const { return time; }
	float getLength() const { return length; }
	void reset() { time = 0; timeout = false; }
};