#include "Enemy.h"
#include "EnemyParameter.h"
#include "../Collision/Collision.h"
#include "../Bullet/Bullet.h"
#include "../Player/Player.h"
#include "../Map/MapManager.h"
#include <stdlib.h>

#define ENEMY_WIDTH (50.0f)
#define ENEMY_HEIGHT (50.0f)
#define ENEMY_RADIUS (20.0f)
#define ENEMY_GRAVITY (0.4f)

EnemyData g_EnemyData[ENEMY_MAX] = {};

#ifdef _DEBUG
int g_DebugBulletInterval = 60;
VECTOR g_DebugBulletMove = { -3.0f, 0.0f, 0.0f };
VECTOR g_DebugBulletAccel = { -0.2f, 0.0f, 0.0f };
#endif

EnemyParameter* g_EnemyMasterParam = NULL;

void LoadEnemy()
{
	FILE* fp;
	fopen_s(&fp, "Data/Enemy/EnemyMasterParameter.bin", "rb");

	if (fp == NULL)
	{
		printf("ファイルを開けませんでした。\n");
		return;
	}

	// ファイルサイズを取得
	fseek(fp, 0, SEEK_END);
	long fileSize = ftell(fp);
	rewind(fp);

	// データ件数を計算
	size_t count = (size_t)fileSize / sizeof(EnemyParameter);

	// 件数分の構造体配列を確保
	g_EnemyMasterParam = (EnemyParameter*)calloc(count, sizeof(EnemyParameter));

	// 全データを配列に読み込む
	if (g_EnemyMasterParam)
	{
		fread_s(g_EnemyMasterParam, sizeof(EnemyParameter) * count, sizeof(EnemyParameter), count, fp);
	}

	fclose(fp);
}

void StepEnemy()
{
	EnemyData* enemy = GetEnemies();
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active) continue;

		const EnemyParameter* param = &g_EnemyMasterParam[enemy->type];

		if (enemy->bulletTimer >= enemy->bulletInterval)
		{
			VECTOR pos = GetCenterRectBody(enemy->body);
			BulletData* bullet = SpawnBullet(pos, param->bulletType);
#ifdef _DEBUG
			bullet->body.move = g_DebugBulletMove;
			bullet->accel = g_DebugBulletAccel;
#endif
			bullet->collisionTag = COLLISION_TAG_ENEMY;
			bullet->ownerBody = &enemy->body;
			PlayerData* player = GetPlayer();
			bullet->targetPos = &player->body.pos;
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
	EnemyData* enemy = GetEnemies();
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		// 死んでいたら処理しない
		if (!enemy->active) return;

		// 当たり判定付きで移動
		MoveWithMapCollision(&enemy->body);

		// 上昇しているもしくは落ちている場合は空中フラグを立てる
		if (enemy->body.move.y < 0.0f || enemy->body.move.y > ENEMY_GRAVITY)
		{
			enemy->body.isAir = true;
		}
	}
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
	free(g_EnemyMasterParam);
}

EnemyData* SpawnEnemy(VECTOR pos, EnemyType type)
{
	EnemyData* enemy = g_EnemyData;
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active)
		{
			const EnemyParameter* param = &g_EnemyMasterParam[type];
			enemy->type = type;
			enemy->param = param;
			enemy->active = true;
			enemy->body.pos = pos;
			enemy->body.width = ENEMY_WIDTH;
			enemy->body.height = ENEMY_HEIGHT;
#ifdef _DEBUG
			enemy->bulletInterval = g_DebugBulletInterval;
#endif
			enemy->bulletTimer = 0;
			break;
		}
	}

	return enemy;
}

void CheckEnemyBullet()
{
	// 敵と弾丸の当たり判定
	EnemyData* enemy = g_EnemyData;
	for (int i = 0; i < ENEMY_MAX; i++, enemy++)
	{
		if (!enemy->active) continue;

		VECTOR enemyPos = GetCenterRectBody(enemy->body);

		BulletData* bullet = GetBullets();
		for (int j = 0; j < BULLET_MAX; j++, bullet++)
		{
			if (!bullet->isReflect) continue;
			if (bullet->collisionTag == COLLISION_TAG_ENEMY)continue;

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
