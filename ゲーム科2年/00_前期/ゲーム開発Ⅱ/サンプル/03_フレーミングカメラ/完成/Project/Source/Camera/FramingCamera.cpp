#include "FramingCamera.h"
#include "../Player/Player.h"
#include "../MyMath/MyMath.h"

// カメラの高さ
constexpr float CAMERA_HEIGHT = 10.0f;
// カメラの画角
constexpr float FOV = 1.2f;

FramingCamera::FramingCamera() : CameraBase()
{
}

FramingCamera::~FramingCamera()
{
	Fin();
}

void FramingCamera::Step()
{
	// ターゲットがいない場合は何もしない
	if (m_Targets.empty()) return;

	// １．全ターゲットの座標の中点を求める
	VECTOR centerPos = { 0 };
	int count = 0;
	for (Player* player : m_Targets)
	{
		centerPos = MyMath::VecAdd(centerPos, player->GetPos());
		count++;
	}
	centerPos = MyMath::VecScale(centerPos, 1.0f / count);

	// ２．中点の座標から一番遠いターゲットの座標までの距離を求める
	//     これがカメラに収める円の半径となる
	float radius = 0.0f;
	for (Player* player : m_Targets)
	{
		VECTOR vec = MyMath::VecCreate(centerPos, player->GetPos());
		float distance = MyMath::VecLong(vec);
		if (distance > radius)
		{
			radius = distance;
		}
	}

	// ３．半径とsinfを使って、カメラと中点までの距離を求める
	//　　 sinfには画角の半分の角度を渡すこと
	float distance = radius / sinf(FOV / 2.0f);

	// ここから先はゲームに合わせて調整してね

	// 注視点
	m_Target = centerPos;

	// 今回は真後ろに離す
	m_Pos = m_Target;
	m_Pos.y += CAMERA_HEIGHT;
	m_Pos.z -= distance;
}

void FramingCamera::Update()
{
	SetCameraPositionAndTargetAndUpVec(m_Pos, m_Target, m_UpVec);
}

void FramingCamera::Draw()
{
#ifdef _DEBUG
	// デバッグ用の描画があればここに書く




#endif
}
