#pragma once
#include "DxLib.h"
#include "../Enemy/EnemyParameter.h"

void LoadEnemy();
void StepEnemy();
void UpdateEnemy();
void DrawEnemy();
void FinEnemy();

EnemyData* SpawnEnemy(VECTOR pos, EnemyType type);
void CheckEnemyBullet();

EnemyData* GetEnemies();
