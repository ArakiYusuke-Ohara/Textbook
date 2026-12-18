#include "Enemy.h"
#include "EnemyParameter.h"
#include "../Collision/Collision.h"
#include "../Bullet/Bullet.h"

#define ENEMY_WIDTH (50.0f)
#define ENEMY_HEIGHT (50.0f)
#define ENEMY_RADIUS (20.0f)

EnemyData g_EnemyData[ENEMY_MAX] = { 0 };

void StepEnemy()
{
	EnemyData* enemy = GetEnemies();
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active) continue;

		if (enemy->bulletTimer >= enemy->bulletInterval)
		{
			BulletData* bullet = SpawnBullet(enemy->body.pos);
			bullet->body.move.x = -10.0f;
			bullet->ownerBody = &enemy->body;
			enemy->bulletTimer = 0;
		}
		else
		{
			enemy->bulletTimer++;
		}
	}
}

void UpdateEnemy()
{
}

void DrawEnemy()
{
	EnemyData* enemy = GetEnemies();
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active) continue;

		Box box = GetBox(enemy->body);
		DrawBox((int)box.pos1.x, (int)box.pos1.y, (int)box.pos2.x, (int)box.pos2.y, GetColor(0, 255, 0), TRUE);

#ifdef _DEBUG
		VECTOR pos = GetCenterRectBody(enemy->body);
		DrawCircle((int)pos.x, (int)pos.y, (int)ENEMY_RADIUS, GetColor(0, 0, 0), FALSE);
#endif
	}

}

void FinEnemy()
{
}

EnemyData* SpawnEnemy(VECTOR pos)
{
	EnemyData* enemy = g_EnemyData;
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active)
		{
			enemy->active = true;
			enemy->body.pos = pos;
			enemy->body.width = ENEMY_WIDTH;
			enemy->body.height = ENEMY_HEIGHT;
			enemy->bulletInterval = 60;
			enemy->bulletTimer = 0;
			break;
		}
	}

	return enemy;
}

void CheckEnemyBullet()
{
	// “G‚Æ’eŠÛ‚Ì“–‚½‚è”»’è
	EnemyData* enemy = g_EnemyData;
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active) continue;

		VECTOR enemyPos = GetCenterRectBody(enemy->body);

		BulletData* bullet = GetBullets();
		for (int j = 0; j < BULLET_MAX; j++, bullet++)
		{
			if (!bullet->isReflect) continue;
			Circle bulletCircle = GetCircle(bullet->body);
			if (CheckCircleCircle(enemyPos.x, enemyPos.y, ENEMY_RADIUS, bulletCircle.pos.x, bulletCircle.pos.y, bulletCircle.r))
			{
				bullet->active = false;
			}
		}
	}
}

EnemyData* GetEnemies()
{
	return g_EnemyData;
}
