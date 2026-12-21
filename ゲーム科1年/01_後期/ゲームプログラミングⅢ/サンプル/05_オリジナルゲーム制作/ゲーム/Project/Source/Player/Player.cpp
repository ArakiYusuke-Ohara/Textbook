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
#define PLAYER_REFLECT_BASE_SPEED (30.0f)

// ジャンプ力
#define PLAYER_JUMP_POWER (-12.0f)
// 重力
#define PLAYER_GRAVITY (0.4f)

// 矩形判定のサイズ
#define PLAYER_BOX_COLLISION_WIDTH (50)
#define PLAYER_BOX_COLLISION_HEIGHT (50)

// 弾丸
#define BULLET_INTERVAL (8)
#define BULLET_SPEED (10.0f)

// バリア
#define BARRIER_INTERVAL (30)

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
	if (g_PlayerData.barrierInterval > 0) g_PlayerData.barrierInterval--;

	// 左入力
	if (IsInputKey(KEY_LEFT))
	{
		g_PlayerData.body.move.x = -PLAYER_MOVE_SPEED;
		g_PlayerData.isTurn = true;
	}
	// 右入力
	else if (IsInputKey(KEY_RIGHT))
	{
		g_PlayerData.body.move.x = PLAYER_MOVE_SPEED;
		g_PlayerData.isTurn = false;
	}

	// ジャンプ
	if (IsTriggerKey(KEY_Z))
	{
		g_PlayerData.body.move.y = PLAYER_JUMP_POWER;
	}

	// 通常攻撃
	if (IsTriggerKey(KEY_X) && g_PlayerData.barrierInterval <= 0)
	{
		VECTOR pos = GetCenterRectBody(g_PlayerData.body);
		BulletData* bullet =  SpawnBullet(pos, BULLET_TYPE_PLAYER);
		bullet->collisionTag = COLLISION_TAG_PLAYER;
		bullet->body.move.x = g_PlayerData.isTurn ? -bullet->body.move.x : bullet->body.move.x;
		g_PlayerData.bulletInterval = BULLET_INTERVAL;
	}

	// リフレクト
	if (IsTriggerKey(KEY_C) && g_PlayerData.barrierInterval <= 0)
	{
		g_PlayerData.barrierCircle = SpawnExpandingCircle();
		g_PlayerData.barrierInterval = BARRIER_INTERVAL;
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
	if (g_PlayerData.barrierCircle)
	{
		VECTOR pos = GetCenterRectBody(g_PlayerData.body);
		g_PlayerData.barrierCircle->x = pos.x;
		g_PlayerData.barrierCircle->y = pos.y;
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
		if (bullet->collisionTag == COLLISION_TAG_PLAYER)continue;

		VECTOR playerPos = GetCenterRectBody(g_PlayerData.body);
		Circle bulletCircle = GetCircle(bullet->body);
		if (CheckCircleCircle(playerPos.x, playerPos.y, PLAYER_RADIUS, bulletCircle.pos.x, bulletCircle.pos.y, bulletCircle.r))
		{
			bullet->active = false;
		}
	}
}

void CheckPlayerBarrier()
{
	if (!g_PlayerData.active) return;

	if (!g_PlayerData.barrierCircle) return;
	if (!g_PlayerData.barrierCircle->active) return;

	// 反射円と弾丸の当たり判定
	ExpandingCircleData* barrier = g_PlayerData.barrierCircle;
	BulletData* bullet = GetBullets();
	for (int i = 0; i < BULLET_MAX; i++, bullet++)
	{
		if (!bullet) continue;
		if (!bullet->active) continue;
		if (bullet->isReflect) continue;
		if (bullet->collisionTag == COLLISION_TAG_PLAYER)continue;

		Circle bulletCircle = GetCircle(bullet->body);
		if (CheckCircleCircle(barrier->x, barrier->y, barrier->radius, bulletCircle.pos.x, bulletCircle.pos.y, bulletCircle.r))
		{
			// ギリギリで防ぐと反射する
			bool isReflect = false;
			if (barrier->timeCounter <= 3)
			{
				isReflect = true;
			}

			if (isReflect)
			{
				// 撃った敵に向かって跳ね返る
				VECTOR targetPos = GetCenterRectBody(*bullet->ownerBody);
				VECTOR reflectVec = VecCreate(bulletCircle.pos, targetPos);
				reflectVec = VecNormalize(reflectVec);
				reflectVec = VecScale(reflectVec, PLAYER_REFLECT_BASE_SPEED);
				bullet->isReflect = true;
				bullet->body.move = reflectVec;
				bullet->life = 60;
				bullet->stepType = BULLET_STEP_TYPE_NORMAL;
				bullet->accel = VGet(0.0f, 0.0f, 0.0f);
				bullet->collisionTag = COLLISION_TAG_PLAYER;
			}
			else
			{
				bullet->active = false;
			}
		}
	}
}
