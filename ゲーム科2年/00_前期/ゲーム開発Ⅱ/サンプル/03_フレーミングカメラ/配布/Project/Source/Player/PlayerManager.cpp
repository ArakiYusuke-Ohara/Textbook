#include "PlayerManager.h"
#include "Player.h"

// 静的変数の初期化
PlayerManager* PlayerManager::m_Instance = nullptr;

// コンストラクタ
PlayerManager::PlayerManager()
{
}

// デストラクタ
PlayerManager::~PlayerManager()
{
	// 削除時の後始末忘れを防止する
	Fin();
}

Player* PlayerManager::CreatePlayer()
{
	Player* player = new Player;
	player->SetPlayerNumber((int)m_Players.size());
	m_Players.push_back(player);

	return player;
}

Player* PlayerManager::CreatePlayer(VECTOR pos)
{
	Player* player = CreatePlayer();
	player->SetPos(pos);

	return player;
}

Player* PlayerManager::CreatePlayer(VECTOR pos, VECTOR rot, VECTOR scale)
{
	Player* player = CreatePlayer();
	player->SetTransform(pos, rot, scale);

	return player;
}

void PlayerManager::Init()
{
}

void PlayerManager::Load()
{
	m_Handle = MV1LoadModel("Data/Player/Player.x");
}

void PlayerManager::Start()
{
	for (Player* player : m_Players)
	{
		int handle = MV1DuplicateModel(m_Handle);
		player->SetHandle(handle);
		player->Start();
	}
}

void PlayerManager::Step()
{
	for (Player* player : m_Players)
	{
		player->Step();
	}
}

void PlayerManager::Update()
{
	for (Player* player : m_Players)
	{
		player->Update();
	}
}

void PlayerManager::Draw()
{
	for (Player* player : m_Players)
	{
		player->Draw();
	}
}

void PlayerManager::Fin()
{
	for (Player* player : m_Players)
	{
		player->Fin();
	}
}
