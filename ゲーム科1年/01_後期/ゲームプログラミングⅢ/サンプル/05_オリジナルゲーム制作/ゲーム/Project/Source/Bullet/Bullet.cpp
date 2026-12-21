#include "Bullet.h"
#include "../Collision/Collision.h"
#include "../Math/MyMath.h"

BulletData g_BulletData[BULLET_MAX] = {};

// 種類ごとのステップ処理
void StepStraight(BulletData* bullet);
void StepVWave(BulletData* bullet);
void StepHWave(BulletData* bullet);
void StepHoming(BulletData* bullet);

// ステップ処理の関数ポインタ配列
void (*g_StepFunc[])(BulletData*) = {
	StepStraight,
	StepVWave,
	StepHWave,
	StepHoming,
};

BulletParameter* g_BulletMasterParam = NULL;

void LoadBullet()
{
	FILE* fp;
	fopen_s(&fp, "Data/Bullet/BulletMasterParameter.bin", "rb");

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
	size_t count = (size_t)fileSize / sizeof(BulletParameter);

	// 件数分の構造体配列を確保
	g_BulletMasterParam = (BulletParameter*)calloc(count, sizeof(BulletParameter));

	// 全データを配列に読み込む
	if (g_BulletMasterParam)
	{
		fread_s(g_BulletMasterParam, sizeof(BulletParameter) * count, sizeof(BulletParameter), count, fp);
	}

	fclose(fp);
}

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

		// 種類ごとの更新
		BulletStepType type =  bullet->param->stepType;
		g_StepFunc[type](bullet);
	}
}

void DrawBullet()
{
	BulletData* bullet = GetBullets();
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet->active) continue;

		Circle c = GetCircle(bullet->body);
		int r = bullet->param->colorR;
		int g = bullet->param->colorG;
		int b = bullet->param->colorB;
		DrawCircle((int)c.pos.x, (int)c.pos.y, (int)c.r, GetColor(r, g, b));
	}
}

void FinBullet()
{
}

BulletData* SpawnBullet(VECTOR pos, BulletType type)
{
	BulletData* bullet = g_BulletData;
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet->active)
		{
			const BulletParameter* param = &g_BulletMasterParam[type];
			bullet->param = param;
			bullet->active = true;
			bullet->isReflect = false;
			bullet->body.pos = bullet->spawnPos = pos;
			bullet->body.move = param->velocity;
			bullet->accel = param->accel;
			bullet->body.radius = param->radius;
			bullet->life = param->life;
			bullet->angle = 0.0f;
			bullet->stepType = param->stepType;
			break;
		}
	}

	return bullet;
}

BulletData* GetBullets()
{
	return g_BulletData;
}


// ここから下は種類ごとのステップ処理

// 直進
void StepStraight(BulletData* bullet)
{
	bullet->body.pos = VecAdd(bullet->body.pos, bullet->body.move);
	bullet->body.move = VecAdd(bullet->body.move, bullet->accel);
}

void StepVWave(BulletData* bullet)
{
	bullet->body.pos.x += bullet->body.move.x;
	bullet->body.pos.y = bullet->spawnPos.y + sinf(bullet->angle) * bullet->body.move.y;
	bullet->angle += 0.1f;
	bullet->body.move = VecAdd(bullet->body.move, bullet->accel);
}

void StepHWave(BulletData* bullet)
{
	bullet->body.pos.x += bullet->spawnPos.x + sinf(bullet->angle) * bullet->body.move.x;
	bullet->body.pos.y = bullet->spawnPos.y + bullet->body.move.y;
	bullet->angle += 0.1f;
	bullet->body.move = VecAdd(bullet->body.move, bullet->accel);
}

void StepHoming(BulletData* bullet)
{
	VECTOR vec = VecCreate(bullet->body.pos, *bullet->targetPos);
	vec = VecNormalize(vec);
	bullet->body.move = VecScale(vec, 5.0f);
	bullet->body.pos = VecAdd(bullet->body.pos, bullet->body.move);
}
