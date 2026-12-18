#pragma once
#include "DxLib.h"

struct Body
{
	bool isAir;
	VECTOR pos;
	VECTOR move;
	float width;
	float height;
	float radius;
};

struct Box
{
	VECTOR pos1;
	VECTOR pos2;
};

struct Circle
{
	VECTOR pos;
	float r;
};
