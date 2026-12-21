#pragma once
#include "DxLib.h"
#include "../Collision/CollisionParameter.h"

#define BULLET_MAX (256)
#define BULLET_RADIUS (25.0f)
#define BULLET_LIFE (300)

enum BulletType 
{
	BULLET_TYPE_PLAYER,
	BULLET_TYPE_ENEMY_DEBUG_A,
};

enum BulletStepType
{
	BULLET_STEP_TYPE_NORMAL,
	BULLET_STEP_TYPE_V_WAVE,
	BULLET_STEP_TYPE_H_WAVE,
	BULLET_STEP_HOMING,
	BULLET_STEP_TYPE_MAX
};

struct BulletParameter
{
	BulletType type;
	BulletStepType stepType;
	VECTOR velocity;
	VECTOR accel;
	int colorR;
	int colorG;
	int colorB;
	int life;
	float radius;
};

struct BulletData
{
	bool active;
	bool isReflect;
	const BulletParameter* param;
	BulletStepType stepType;
	CollisionTag collisionTag;
	Body body;
	const Body* ownerBody;
	VECTOR spawnPos;
	VECTOR accel;
	const VECTOR* targetPos;
	int life;
	float angle;
};
