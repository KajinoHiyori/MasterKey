//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[result.cpp]
//
//======================================================================================
#include "main.h"
#include "result.h"
#include "game.h"
#include "fade.h"
#include "title.h"
#include "effect.h"
#include "shadow.h"
#include "auto_player.h"
#include "meshfield.h"
#include "meshwall.h"
#include "camera.h"
#include "light.h"
#include "input.h"
#include "ranking_num.h"
#include "decoration.h"
#include "sound.h"
#include "color.h"

// マクロ定義
#define NEXT_MODE	(720)		// 次のモードへの遷移時間
#define WIDTH		(650.0f)	// 幅
#define HEIGHT		(370.0f)	// 高さ
#define FIELD_W		(300)		// 自動配置の幅
#define FIELD_D		(300)		// 自動配置の幅
#define EFFECT_H	(100.0f)	// 自動配置の高度
#define FALL		(10)		// 自動配置間隔
#define FALLING		(7)			// 落下間隔
#define COL_MAX		(1000)		// 色の最大数
#define SIZE		(15.0f)		// エフェクトの大きさ
#define RAND_LEFT	((float)((rand() % FIELD_W) - FIELD_W - FIELD_W / 2))	// ランダム配置左
#define RAND_CENTER	((float)((rand() % FIELD_W) - FIELD_W + FIELD_W / 2))	// ランダム配置中央
#define RAND_RIGHT	((float)((rand() % FIELD_W) + FIELD_W / 2))				// ランダム配置右
#define RAND_BACK	((float)((rand() % FIELD_D) + FIELD_D / 2))				// ランダム配置奥
#define RAND_MIDDLE	((float)((rand() % FIELD_D) - FIELD_D / 2))				// ランダム配置中心
#define RAND_FRONT	((float)((rand() % FIELD_D) - FIELD_D - FIELD_D / 2))	// ランダム配置手前
#define RAND_COLOR	((float)(rand() % COL_MAX) / COL_MAX)					// 配色のランダム
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// xyz0.0f
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// カメラの向き
#define CLEARDISTANCE	(145.0f)	// 視点注視点間の距離
#define CLEARPOS_V		(D3DXVECTOR3(0.0f, 0.0f, -pCamera->fDistance))	// 視点の位置
#define CLEARPOS_R		(D3DXVECTOR3(0.0f, -2.0f, 0.0f))	// 注視点の位置
#define OVERDISTANCE	(100.0f)	// 視点注視点間の距離
#define OVERROT			(D3DXVECTOR3(0.0f, -D3DX_PI / 4, 0.0f))	// カメラのrot
#define OVERPOS_V		(D3DXVECTOR3(0.0f, -50.0f, -pCamera->fDistance))	// 視点の位置
#define OVERPOS_R		(D3DXVECTOR3(0.0f, -20.0f, 0.0f))	// 注視点の位置

// グローバル変数
int g_nNextMode;		// ランキング画面への遷移
int g_nCounterEffect;	// エフェクトの落下間隔を管理

//======================================================================================
// リザルトの初期化処理
//======================================================================================
void InitResult(void)
{
	StopVibration();
	StopSound();

	// カメラの初期化処理
	InitCamera();

	// ライトの初期化処理
	InitLight();

	// 影の初期化処理
	InitShadow();

	// フィールドの初期化処理
	InitMeshField();

	// 壁の初期化処理
	InitMeshWall();

	// タイトルプレイヤーの初期化処理
	InitAutoPlayer();
	
	// エフェクトの初期化処理
	InitEffect();

	// 飾りの初期化
	InitDecoration();

	// 初期化
	g_nNextMode = RESET_DATA;			// リザルト画面への遷移
	g_nCounterEffect = RESET_DATA;

	ENDING ending = GetEnding();
	if (ending == ENDING_CLEAR)
	{ // ゲームクリア
		// カメラの位置を設定
		Camera* pCamera = GetCamera();
		pCamera->fDistance = CLEARDISTANCE;
		pCamera->posV = CLEARPOS_V;
		pCamera->posVDest = CLEARPOS_V;
		pCamera->posR = CLEARPOS_R;
		pCamera->posRDest = CLEARPOS_R;
		pCamera->vecU = VEC_U;
		pCamera->rot = DEFAULT;
		pCamera->rotDest = DEFAULT;
		SetAutoMotion(MOTIONTYPE_ACTION, false, 0);
		ClearDecoration();
		PlaySound(BGM_CLEAR);
	}
	else
	{ // ゲームオーバー
		// カメラの位置を設定
		Camera* pCamera = GetCamera();
		pCamera->fDistance = OVERDISTANCE;
		pCamera->posV = OVERPOS_V;
		pCamera->posVDest = OVERPOS_V;
		pCamera->posR = OVERPOS_R;
		pCamera->posRDest = OVERPOS_R;
		pCamera->vecU = VEC_U;
		pCamera->rot = OVERROT;
		pCamera->rotDest = OVERROT;
		SetAutoMotion(MOTIONTYPE_JUMP, false, 0);
		OverDecoration();
		SetLightColors(D3DXCOLOR(0.500f, 0.750f, 1.000f, 1.000f), D3DXCOLOR(0.350f, 0.525f, 0.700f, 1.000f), D3DXCOLOR(0.250f, 0.375f, 0.500f, 1.000f));
		PlaySound(BGM_OVER);
	}
}

//======================================================================================
// リザルトの終了処理
//======================================================================================
void UninitResult(void)
{
	// BGMの停止
	StopSound();

	// カメラの終了処理
	UninitCamera();

	// ライトの終了処理
	UninitLight();

	// フィールドの初期化処理
	UninitMeshField();

	// 壁の初期化処理
	UninitMeshWall();

	// タイトルプレイヤーの終了処理
	UninitAutoPlayer();

	// 飾りの終了処理
	UninitDecoration();

	// 影の終了処理
	UninitShadow();

	// バイブレーションの停止
	StopVibration();

	// エフェクトの終了処理
	UninitEffect();
}

//======================================================================================
// リザルトの更新処理
//======================================================================================
void UpdateResult(void)
{
	// 現在のフェードの状態を管理
	FADE fade = GetFade();

	// カメラの更新処理
	UpdateCamera();

	// ライトの更新処理
	UpdateLight();

	// フィールドの更新処理
	UpdateMeshField();

	// 壁の更新処理
	UpdateMeshWall();

	// タイトルプレイヤーの更新処理
	UpdateAutoPlayer();
	
	// 飾りの更新処理
	UpdateDecoration();

	// 影の更新処理
	UpdateShadow();

	// エフェクトの更新処理
	UpdateEffect();

	ENDING ending = GetEnding();
	if (ending == ENDING_CLEAR)
	{
		ClearEffect();
	}
	else
	{
		OverEffect();
	}

	if (fade == FADE_NONE)	// フェードをしていない場合
	{
		g_nNextMode++;
		if (g_nNextMode >= NEXT_MODE)
		{
			SetFade(MODE_RANKING);
		}
		else if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_A) == true || GetJoypadTrigger(JOYKEY_START) == true))
		{ // ENTERキー / Aボタン / STARTボタンが押された場合、ゲーム画面に遷移
			PlaySound(SE_ENTER);
			SetFade(MODE_RANKING);
			SetVibration(10000, 100000, 10);
		}
	}
}

//======================================================================================
// リザルトの描画処理
//======================================================================================
void DrawResult(void)
{
	// カメラの設置
	SetCamera();

	// フィールドの初期化処理
	DrawMeshField();

	// 壁の初期化処理
	DrawMeshWall();

	// タイトルプレイヤーの描画処理
	DrawAutoPlayer();

	// 影の描画処理
	DrawShadow();

	// エフェクトの描画処理
	DrawEffect();

	// 飾りの描画処理
	DrawDecoration();	
}

//======================================================================================
// クリア時のエフェクト処理
//======================================================================================
void ClearEffect(void)
{
	if (g_nCounterEffect % FALL == RESET_DATA)
	{
		for (int nCntEfftct = RESET_DATA; nCntEfftct < FALLING; nCntEfftct++)
		{
			// 左奥にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_LEFT, EFFECT_H, RAND_BACK), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 中央奥にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_CENTER, EFFECT_H, RAND_BACK), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 右奥にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_RIGHT, EFFECT_H, RAND_BACK), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 左中心にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_LEFT, EFFECT_H, RAND_MIDDLE), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 中央中心にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_CENTER, EFFECT_H, RAND_MIDDLE), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 右中心にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_RIGHT, EFFECT_H, RAND_MIDDLE), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 左手前にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_LEFT, EFFECT_H, RAND_FRONT), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 中央手前にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_CENTER, EFFECT_H, RAND_FRONT), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 右手前にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_RIGHT, EFFECT_H, RAND_FRONT), DEFAULT, D3DXCOLOR(RAND_COLOR, RAND_COLOR, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);
		}
	}
	g_nCounterEffect++;
}

//======================================================================================
// 失敗時のエフェクト処理
//======================================================================================
void OverEffect(void)
{
	if (g_nCounterEffect % FALL == RESET_DATA)
	{
		for (int nCntEfftct = RESET_DATA; nCntEfftct < FALLING; nCntEfftct++)
		{
			// 左奥にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_LEFT, EFFECT_H, RAND_BACK), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 中央奥にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_CENTER, EFFECT_H, RAND_BACK), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 右奥にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_RIGHT, EFFECT_H, RAND_BACK), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 左中心にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_LEFT, EFFECT_H, RAND_MIDDLE), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 中央中心にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_CENTER, EFFECT_H, RAND_MIDDLE), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 右中心にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_RIGHT, EFFECT_H, RAND_MIDDLE), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 左手前にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_LEFT, EFFECT_H, RAND_FRONT), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 中央手前にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_CENTER, EFFECT_H, RAND_FRONT), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);

			// 右手前にエフェクトを降らせる
			SetEffect(D3DXVECTOR3(RAND_RIGHT, EFFECT_H, RAND_FRONT), DEFAULT, D3DXCOLOR(0.0f, RAND_COLOR / 2, RAND_COLOR, 1.0f), EFFECTTYPE_CLEAR, 0.0f, 60, SIZE);
		}
	}
	g_nCounterEffect++;
}

//======================================================================================
// クリア時の飾りを設置
//======================================================================================
void ClearDecoration(void)
{
	// game_clear!
	SetDecoration(D3DXVECTOR3(-180.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(-150.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_G);
	SetDecoration(D3DXVECTOR3(-120.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(-90.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(-60.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-30.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(0.0f,		-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_C);
	SetDecoration(D3DXVECTOR3(30.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_L);
	SetDecoration(D3DXVECTOR3(60.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(90.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(120.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(150.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
	SetDecoration(D3DXVECTOR3(180.0f,	-27.0f, 100.0f), DEFAULT, DECORATIONTYPE_SPACE);

	// congrats!
	SetDecoration(D3DXVECTOR3(-180.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(-150.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(-120.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_C);
	SetDecoration(D3DXVECTOR3(-90.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(-60.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_N);
	SetDecoration(D3DXVECTOR3(-30.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_G);
	SetDecoration(D3DXVECTOR3(0.0f,		-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(30.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(60.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_T);
	SetDecoration(D3DXVECTOR3(90.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_S);
	SetDecoration(D3DXVECTOR3(120.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
	SetDecoration(D3DXVECTOR3(150.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(180.0f,	-58.0f,		100.0f), DEFAULT, DECORATIONTYPE_SPACE);

	// コイン[飾り]の配置
	SetDecoration(D3DXVECTOR3(-150.0f,	-58.0f, 0.0f),	DEFAULT,								DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(-120.0f,	-58.0f, 0.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(-90.0f,	-58.0f, 0.0f),	DEFAULT,								DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(-60.0f,	-58.0f, 0.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(-30.0f,	-58.0f, 0.0f),	DEFAULT,								DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(30.0f,	-58.0f, 0.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(60.0f,	-58.0f, 0.0f),	DEFAULT,								DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(90.0f,	-58.0f, 0.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(120.0f,	-58.0f, 0.0f),	DEFAULT,								DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(150.0f,	-58.0f, 0.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_COIN1);

	// カギ[飾り]の配置
	SetDecoration(D3DXVECTOR3(-180.0f,	3.0f, 100.0f),	DEFAULT,								DECORATIONTYPE_GREENKEY);
	SetDecoration(D3DXVECTOR3(-150.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, -D3DX_PI / 2, 0.0f),	DECORATIONTYPE_CYANKEY);
	SetDecoration(D3DXVECTOR3(-120.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_REDKEY);
	SetDecoration(D3DXVECTOR3(-90.0f,	3.0f, 100.0f),	DEFAULT,								DECORATIONTYPE_GREENKEY);
	SetDecoration(D3DXVECTOR3(-60.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, -D3DX_PI / 2, 0.0f),	DECORATIONTYPE_CYANKEY);
	SetDecoration(D3DXVECTOR3(-30.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_REDKEY);
	SetDecoration(D3DXVECTOR3(0.0f,		3.0f, 100.0f),	DEFAULT,								DECORATIONTYPE_GREENKEY);
	SetDecoration(D3DXVECTOR3(30.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, -D3DX_PI / 2, 0.0f),	DECORATIONTYPE_CYANKEY);
	SetDecoration(D3DXVECTOR3(60.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_REDKEY);
	SetDecoration(D3DXVECTOR3(90.0f,	3.0f, 100.0f),	DEFAULT,								DECORATIONTYPE_GREENKEY);
	SetDecoration(D3DXVECTOR3(120.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, -D3DX_PI / 2, 0.0f),	DECORATIONTYPE_CYANKEY);
	SetDecoration(D3DXVECTOR3(150.0f,	3.0f, 100.0f),	D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f),	DECORATIONTYPE_REDKEY);
	SetDecoration(D3DXVECTOR3(180.0f,	3.0f, 100.0f),	DEFAULT,								DECORATIONTYPE_GREENKEY);
}

//======================================================================================
// 失敗時の飾りを設置
//======================================================================================
void OverDecoration(void)
{
	// game_over[depth]
	SetDecoration(D3DXVECTOR3(-120.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_G);
	SetDecoration(D3DXVECTOR3(-90.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(-60.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(-30.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(0.0f,		-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(30.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(60.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_V);
	SetDecoration(D3DXVECTOR3(90.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(120.0f,	-27.0f, 100.0f),	DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(-120.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(-90.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-60.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_V);
	SetDecoration(D3DXVECTOR3(-30.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(0.0f,		-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(30.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(60.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(90.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(120.0f,	-57.0f, 100.0f), DEFAULT, DECORATIONTYPE_G);

	// game_over[left]
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, 70.0f),		DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, 40.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, 10.0f),		DEFAULT, DECORATIONTYPE_V);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, -20.0f),		DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, -50.0f),		DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, -80.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, -110.0f),	DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, -140.0f),	DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(-150.0f, -27.0f, -170.0f),	DEFAULT, DECORATIONTYPE_G);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, 70.0f),		DEFAULT, DECORATIONTYPE_G);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, 40.0f),		DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, 10.0f),		DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, -20.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, -50.0f),		DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, -80.0f),		DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, -110.0f),	DEFAULT, DECORATIONTYPE_V);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, -140.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-150.0f, -57.0f, -170.0f),	DEFAULT, DECORATIONTYPE_R);

	// game_over[right]
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, 70.0f),		DEFAULT, DECORATIONTYPE_G);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, 40.0f),		DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, 10.0f),		DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, -20.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, -50.0f),		DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, -80.0f),		DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, -110.0f),		DEFAULT, DECORATIONTYPE_V);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, -140.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(150.0f, -27.0f, -170.0f),		DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, 70.0f),		DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, 40.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, 10.0f),		DEFAULT, DECORATIONTYPE_V);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, -20.0f),		DEFAULT, DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, -50.0f),		DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, -80.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, -110.0f),		DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, -140.0f),		DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(150.0f, -57.0f, -170.0f),		DEFAULT, DECORATIONTYPE_G);

	SetDecoration(D3DXVECTOR3(-50.0f, 0.0f, 300.0f),	D3DXVECTOR3(0.0f, 0.0f, D3DX_PI / 3), DECORATIONTYPE_CLOCK);

}