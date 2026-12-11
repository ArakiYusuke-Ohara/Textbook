#pragma once
#include "DxLib.h"
#include "CameraBase.h"

// ƒJƒƒ‰ƒNƒ‰ƒX
class DebugCamera : public CameraBase
{
public:
	DebugCamera();
	~DebugCamera();

public:
	void Start() override;
	void Step() override;
	void Update() override;
	void Draw() override;

private:
	float m_Move;
};