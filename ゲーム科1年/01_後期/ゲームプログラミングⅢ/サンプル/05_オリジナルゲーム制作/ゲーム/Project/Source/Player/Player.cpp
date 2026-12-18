#include "DxLib.h"
#include "Player.h"
#include "../Input/Input.h"
#include "../Collision/Collision.h"
#include "../Sound/SoundManager.h"
#include "../Map/MapChip.h"
#include "../Map/MapManager.h"
#include "../ExpandingCircle/ExpandingCircle.h"
#include "../Math/MyMath.h"
#include "../Bullet/Bullet.h"

// プレイヤー設定関連
#define PLAYER_WIDTH (50.0f)
#define PLAYER_HEIGHT (50.0f)
#define PLAYER_DEFAULT_POS_X (100.0f)
#define PLAYER_DEFAULT_POS_Y (600.0f)
#define PLAYER_MOVE_SPEED (4.0f)
#define PLAYER_RADIUS (18.0f)
#define PLAYER_REFLECT_BASE_SPEED (10.0f)

// ジャンプ力
#define PLAYER_JUMP_POWER (-12.0f)
// 重力
#define PLAYER_GRAVITY (0.4f)

// 矩形判定のサイズ
#define PLAYER_BOX_COLLISION_WIDTH (50)
#define PLAYER_BOX_COLLISION_HEIGHT (50)

// 反射円インターバル
#define REFRECT_INTERVAL (30)

PlayerData g_PlayerData = { 0 };

void InitPlayer()
{
}

void LoadPlayer()
{

}

void StartPlayer()
{
	// 生存フラグを立てる
	g_PlayerData.active = true;

	// 初期位置設定
	g_PlayerData.body.pos.x = PLAYER_DEFAULT_POS_X;
	g_PlayerData.body.pos.y = PLAYER_DEFAULT_POS_Y;

	// サイズ設定
	g_PlayerData.body.width = PLAYER_WIDTH;
	g_PlayerData.body.height = PLAYER_HEIGHT;

}

void StepPlayer()
{
	// 死んでいたら何もしない
	if (!g_PlayerData.active)
	{
		return;
	}

	// X移動量は毎回リセットする
	g_PlayerData.body.move.x = 0.0f;

	// Y移動量に重力を反映
	g_PlayerData.body.move.y += PLAYER_GRAVITY;

	// インターバル処理
	if (g_PlayerData.reflectInterval > 0) g_PlayerData.reflectInterval--;

	// 左入力
	if (IsInputKey(KEY_LEFT))
	{
		g_PlayerData.body.move.x = -PLAYER_MOVE_SPEED;
	}
	// 右入力
	else if (IsInputKey(KEY_RIGHT))
	{
		g_PlayerData.body.move.x = PLAYER_MOVE_SPEED;
	}

	// 上入力
	if (IsTriggerKey(KEY_UP))
	{
		g_PlayerData.body.move.y = PLAYER_JUMP_POWER;
	}

	// Z入力
	if (IsTriggerKey(KEY_Z) && g_PlayerData.reflectInterval <= 0)
	{
		g_PlayerData.reflectCircle = SpawnExpandingCircle();
		g_PlayerData.reflectInterval = REFRECT_INTERVAL;
	}
}

void UpdatePlayer()
{
	// 死んでいたら処理しない
	if (!g_PlayerData.active) return;

	// 当たり判定付きで移動
	MoveWithMapCollision(&g_PlayerData.body);

	// 上昇しているもしくは落ちている場合は空中フラグを立てる
	if (g_PlayerData.body.move.y < 0.0f || g_PlayerData.body.move.y > PLAYER_GRAVITY)
	{
		g_PlayerData.body.isAir = true;
	}

	// 反射円追従
	if (g_PlayerData.reflectCircle)
	{
		VECTOR pos = GetCenterRectBody(g_PlayerData.body);
		g_PlayerData.reflectCircle->x = pos.x;
		g_PlayerData.reflectCircle->y = pos.y;
	}
}

void DrawPlayer()
{
	// 死んでいたら処理しない
	if (!g_PlayerData.active) return;

	Box box = GetBox(g_PlayerData.body);
	DrawBox((int)box.pos1.x, (int)box.pos1.y, (int)box.pos2.x, (int)box.pos2.y, GetColor(0, 0, 255), TRUE);
}

void FinPlayer()
{

}

PlayerData* GetPlayer()
{
	return &g_PlayerData;
}

void CheckPlayerBullet()
{
	if (!g_PlayerData.active) return;

	BulletData* bullet = GetBullets();
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet) continue;
		if (!bullet->active) continue;
		if (bullet->isReflect) continue;

		VECTOR playerPos = GetCenterRectBody(g_PlayerData.body);
		Circle bulletCircle = GetCircle(bullet->body);
		if (CheckCircleCircle(playerPos.x, playerPos.y, PLAYER_RADIUS, bulletCircle.pos.x, bulletCircle.pos.y, bulletCircle.r))
		{
			bullet->active = false;
		}
	}
}

void CheckPlayerReflect()
{
	if (!g_PlayerData.active) return;

	if (!g_PlayerData.reflectCircle) return;
	if (!g_PlayerData.reflectCircle->active) return;

	// 反射円と弾丸の当たり判定
	ExpandingCircleData* reflect = g_PlayerData.reflectCircle;
	BulletData* bullet = GetBullets();
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet) continue;
		if (!bullet->active) continue;
		if (bullet->isReflect) continue;

		Circle bulletCircle = GetCircle(bullet->body);
		if (CheckCircleCircle(reflect->x, reflect->y, reflect->radius, bulletCircle.pos.x, bulletCircle.pos.y, bulletCircle.r))
		{
			// ギリギリかどうかで跳ね返りレベルを決める
			int level = 1;
			if (reflect->timeCounter <= 3)
			{
				level = 3;
			}
			else if (reflect->timeCounter <= 8)
			{
				level = 2;
			}

			// 撃った敵に向かって跳ね返る
			VECTOR reflectVec = VecCreate(bulletCircle.pos, bullet->ownerBody->pos);
			reflectVec = VecNormalize(reflectVec);
			reflectVec = VecScale(reflectVec, PLAYER_REFLECT_BASE_SPEED * level);
			bullet->isReflect = true;
			bullet->body.move = reflectVec;
			bullet->life = 60;
			bullet->reflectLevel = level;
		}
	}
}
