#pragma once
#include "DxLib.h"
#include "CameraBase.h"

class Player;

// カメラクラス
class Camera : public CameraBase
{
public:
	Camera();	// コンストラクタ
	~Camera();	// デストラクタ

public:
	// 初期化～終了関数はCameraBaseからoverrideする
	// これでCameraBaseポインタ変数からCameraクラスの関数が呼べる
	void Start() override;
	void Step() override;
	void Update() override;
	void Draw() override;

	// Cameraクラス専用で必要な関数があれば追加で書く

private:
	// Cameraクラス専用で使用する変数を書く
	Player* m_TargetPlayer;
};


