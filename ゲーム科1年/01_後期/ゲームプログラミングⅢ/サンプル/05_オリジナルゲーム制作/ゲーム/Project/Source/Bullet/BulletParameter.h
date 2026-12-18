#pragma once
#include "../Collision/CollisionParameter.h"

#define BULLET_MAX (256)
#define BULLET_RADIUS (25.0f)
#define BULLET_LIFE (300)

struct BulletData
{
	bool active;
	bool isReflect;
	Body body;
	const Body* ownerBody;
	int life;
	int reflectLevel;
};
