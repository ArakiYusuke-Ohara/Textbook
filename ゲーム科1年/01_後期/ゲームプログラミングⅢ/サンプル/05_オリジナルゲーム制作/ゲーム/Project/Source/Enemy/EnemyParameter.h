#pragma once
#include "../Collision/CollisionParameter.h"

#define ENEMY_MAX (256)

struct EnemyData
{
	bool active;
	Body body;
	int bulletTimer;
	int bulletInterval;
};
