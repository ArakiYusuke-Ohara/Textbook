#include "CameraBase.h"

constexpr float CAMERA_NEAR_CLIP = 0.01f;
constexpr float CAMERA_FAR_CLIP = 1000.0f;

CameraBase::CameraBase()
{
	m_Pos = VGet(0.0f, 0.0f, 0.0f);
	m_Rot = VGet(0.0f, 0.0f, 0.0f);
	m_Target = VGet(0.0f, 0.0f, 0.0f);
	m_UpVec = VGet(0.0f, 0.0f, 0.0f);
}

CameraBase::~CameraBase()
{
}

void CameraBase::Start()
{
	// ニア、ファークリップの設定
	SetCameraNearFar(CAMERA_NEAR_CLIP, CAMERA_FAR_CLIP);
	// アップベクトル設定
	m_UpVec = VGet(0.0f, 1.0f, 0.0f);
}
