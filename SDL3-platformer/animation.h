#pragma once
#include "timer.h"

class Animation
{
	Timer timer;
	int frameCount; // indicates how many animation frames for a particular animation

public:
	Animation() : timer(0), frameCount(0) {} // default constructor
	Animation(int frameCount, float length) : frameCount(frameCount), timer(length)
	{
	}

	float getLength() const { return timer.getLength(); }
	int currentFrame() const
	{
		return static_cast<int>(timer.getTimeout() / timer.getLength() * frameCount); // gets us current frame we want to display on screen
	}

	void step(float deltaTime)
	{
		timer.step(deltaTime);
	}

	bool isDone() const { return timer.isTimeout(); }

};