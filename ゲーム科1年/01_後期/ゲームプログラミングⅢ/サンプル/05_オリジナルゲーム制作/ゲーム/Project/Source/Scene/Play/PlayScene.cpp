#include "DxLib.h"
#include "../../Scene/SceneManager.h"
#include "../../Map/MapManager.h"
#include "../../Enemy/Enemy.h"
#include "../../Bullet/Bullet.h"
#include "../../Player/Player.h"
#include "../../ExpandingCircle/ExpandingCircle.h"
#include "../../Collision/Collision.h"


// 背景のスピード
#define BACK_GROUND_SPEED (-1.5f)

void InitPlayScene()
{
	// プレイヤー初期化
	InitPlayer();

	// マップ初期化
	InitMap();
}

void LoadPlayScene()
{
	// プレイヤーロード
	LoadPlayer();

	LoadEnemy();

	LoadBullet();

	// マップをロード
	LoadMap();
}

void StartPlayScene()
{
	// プレイヤー開始
	StartPlayer();

	// マップを開始
	StartMap();

	EnemyData* enemy = SpawnEnemy(VGet(1000.0f, 800.0f, 0.0f), ENEMY_TYPE_DEBUG_A);
}

void StepPlayScene()
{
	// プレイヤーステップ
	StepPlayer();

	StepEnemy();

	StepBullet();

	StepExpandingCircle();
}

void UpdatePlayScene()
{
	// プレイヤー更新
	UpdatePlayer();

	UpdateEnemy();

	CheckPlayerBarrier();
	CheckPlayerBullet();
	CheckEnemyBullet();
}

void DrawPlayScene()
{
	// マップ描画
	DrawMap();

	// プレイヤー描画
	DrawPlayer();

	DrawEnemy();

	DrawBullet();

	DrawExpandingCircle();
}

void FinPlayScene()
{
	// マップ終了
	FinMap();

	// プレイヤー終了
	FinPlayer();

	FinEnemy();

	FinBullet();
}
