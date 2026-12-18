#pragma once
#include "../Collision/CollisionParameter.h"
#include "DxLib.h"

#define EXPANDING_CIRCLE_MAX (256)

struct ExpandingCircleData
{
	bool active;
	bool fill;
	int time;
	int timeCounter;
	float x;
	float y;
	float radius;
	float startRadius;
	float endRadius;
};

void StepExpandingCircle();
void DrawExpandingCircle();

ExpandingCircleData* SpawnExpandingCircle(VECTOR pos);
ExpandingCircleData* SpawnExpandingCircle();
