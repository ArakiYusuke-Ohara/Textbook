#pragma once
#include "DxLib.h"
#include "../Collision/CollisionParameter.h"
#include "../Bullet/BulletParameter.h"
#define ENEMY_MAX (256)


enum EnemyType
{
	ENEMY_TYPE_DEBUG_A,
};

enum EnemyStepType{
	WALK_A,
	ENEMY_TYPE_MAX,
};

struct EnemyParameter {
	EnemyType type;
	EnemyStepType stepType;
	BulletType bulletType;
};

struct EnemyData
{
	EnemyType type;
	const EnemyParameter* param;
	bool active;
	Body body;
	int bulletTimer;
	int bulletInterval;
};
