#include "ExpandingCircle.h"
#include "../Math/MyMath.h"

ExpandingCircleData g_ExpandingCircles[EXPANDING_CIRCLE_MAX] = {};

void StepExpandingCircle()
{
	ExpandingCircleData* ec = g_ExpandingCircles;
	for (int i = 0; i < EXPANDING_CIRCLE_MAX; i++, ec++)
	{
		if (!ec->active) continue;

		if (ec->timeCounter >= ec->time)
		{
			ec->active = false;
			continue;
		}

		// タイマーに合わせて半径が決まる
		float t = (float)ec->timeCounter / (float)ec->time;
		ec->radius = Lerp(ec->startRadius, ec->endRadius, t);

		ec->timeCounter++;
	}
}

void DrawExpandingCircle()
{
	ExpandingCircleData* ec = g_ExpandingCircles;
	for (int i = 0; i < EXPANDING_CIRCLE_MAX; i++, ec++)
	{
		if (!ec->active) continue;

		DrawCircle((int)ec->x, (int)ec->y, (int)ec->radius, GetColor(0, 255, 255), FALSE);
	}
}

ExpandingCircleData* SpawnExpandingCircle(VECTOR pos)
{
	ExpandingCircleData* ec = g_ExpandingCircles;
	for (int i = 0; i < EXPANDING_CIRCLE_MAX; i++, ec++)
	{
		if (!ec->active)
		{
			ec->active = true;
			ec->fill = false;
			ec->time = 12;
			ec->timeCounter = 0;
			ec->x = pos.x;
			ec->y = pos.y;
			ec->radius = ec->startRadius = 22.0f;
			ec->endRadius = 80.0f;
			break;
		}
	}

	return ec;
}

ExpandingCircleData* SpawnExpandingCircle()
{
	return SpawnExpandingCircle(VGet(0.0f, 0.0f, 0.0f));
}
