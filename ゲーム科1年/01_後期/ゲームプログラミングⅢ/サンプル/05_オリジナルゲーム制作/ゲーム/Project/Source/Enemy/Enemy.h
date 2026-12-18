#pragma once
#include "DxLib.h"

struct EnemyData;

void StepEnemy();
void UpdateEnemy();
void DrawEnemy();
void FinEnemy();

EnemyData* SpawnEnemy(VECTOR pos);
void CheckEnemyBullet();

EnemyData* GetEnemies();
