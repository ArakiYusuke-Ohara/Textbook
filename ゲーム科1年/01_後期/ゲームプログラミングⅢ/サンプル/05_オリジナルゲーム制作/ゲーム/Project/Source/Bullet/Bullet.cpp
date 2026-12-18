#include "Bullet.h"
#include "../Collision/Collision.h"
#include "../Math/MyMath.h"

BulletData g_BulletData[BULLET_MAX] = {};

unsigned int BULLET_COLOR[4] = {
	GetColor(255, 255, 0),
	GetColor(0, 0, 255),
	GetColor(0, 255, 0),
	GetColor(255, 0, 0),
};

void StepBullet()
{
	BulletData* bullet = GetBullets();
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet->active) continue;

		bullet->life--;
		if (bullet->life <= 0)
		{
			bullet->active = false;
			continue;
		}

		bullet->body.pos = VecAdd(bullet->body.pos, bullet->body.move);
	}
}

void DrawBullet()
{
	BulletData* bullet = GetBullets();
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet->active) continue;

		Circle c = GetCircle(bullet->body);
		DrawCircle((int)c.pos.x, (int)c.pos.y, (int)c.r, BULLET_COLOR[bullet->reflectLevel]);
	}
}

void FinBullet()
{
}

BulletData* SpawnBullet(VECTOR pos)
{
	BulletData* bullet = g_BulletData;
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet->active)
		{
			bullet->active = true;
			bullet->isReflect = false;
			bullet->body.pos = pos;
			bullet->body.radius = 12.5f;
			bullet->life = BULLET_LIFE;
			bullet->reflectLevel = 0;
			break;
		}
	}

	return bullet;
}

BulletData* GetBullets()
{
	return g_BulletData;
}
