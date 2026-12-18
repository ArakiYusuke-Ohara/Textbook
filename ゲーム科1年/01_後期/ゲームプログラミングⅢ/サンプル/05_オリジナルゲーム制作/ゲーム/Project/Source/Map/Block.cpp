#include "Block.h"

BlockData g_Blocks[BLOCK_MAX] = { 0 };
int g_BlockHandle[BLOCK_TYPE_MAX] = { 0 };


void InitBlock()
{
	BlockData* block = g_Blocks;
	for (int i = 0; i < BLOCK_MAX; i++, block++)
	{
		block->active = false;
		block->pos = VGet(0.0f, 0.0f, 0.0f);
		block->type = BLOCK_TYPE_NONE;
	}
}

void LoadBlock()
{
}

void StartBlock()
{
}

void StepBlock()
{
}

void DrawBlock()
{
	BlockData* block = g_Blocks;
	for (int i = 0; i < BLOCK_MAX; i++, block++)
	{
		if (block->active)
		{
			int x1 = (int)block->pos.x;
			int y1 = (int)block->pos.y;
			int x2 = (int)block->pos.x + (int)block->width;
			int y2 = (int)block->pos.y + (int)block->height;
			DrawBox(x1, y1, x2, y2, GetColor(160, 160, 160), TRUE);
		}
	}
}

void FinBlock()
{
}

BlockData* CreateBlock(MapChipType type, VECTOR pos)
{
	// 未使用のブロックを探す
	BlockData* block = g_Blocks;
	for (int i = 0; i < BLOCK_MAX; i++, block++)
	{
		if (!block->active)
		{
			// ブロック生成
			block->active = true;
			block->pos = pos;
			block->type = type;
			// 一旦サイズは固定
			block->width = MAP_CHIP_WIDTH;
			block->height = MAP_CHIP_HEIGHT;
			return block;
		}
	}

	return nullptr;
}

BlockData* GetBlocks()
{
	return g_Blocks;
}
