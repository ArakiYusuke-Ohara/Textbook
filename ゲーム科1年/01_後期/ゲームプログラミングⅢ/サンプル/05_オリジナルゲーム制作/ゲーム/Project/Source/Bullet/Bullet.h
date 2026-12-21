#pragma once
#include "BulletParameter.h"

void LoadBullet();
void StepBullet();
void DrawBullet();
void FinBullet();

BulletData* SpawnBullet(VECTOR pos, BulletType type);
BulletData* GetBullets();
