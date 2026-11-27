//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[ranking.cpp]
//
//======================================================================================
#include "main.h"
#include "ranking.h"
#include "ranking_num.h"
#include "ranking_txt.h"
#include "input.h"
#include "fade.h"
#include "sound.h"
#include "shadow.h"
#include "auto_player.h"
#include "decoration.h"
#include "meshfield.h"
#include "meshwall.h"
#include "camera.h"
#include "light.h"
#include "color.h"

// マクロ定義
#define SET_TITLE		(300)		// タイトル画面に遷移
#define ANGLE_DOUBLE	(629)		// 角度の最大数(*2)
#define MAX_ANGLE		(314)		// 角度の最大数
#define ANGLE_ADJUST	(100.0f)	// 角度の値を指定
#define DISTANCE		(100.0f)	// 視点注視点間の距離
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))						// xyz0.0f
#define POS_V			(D3DXVECTOR3(0.0f, -50.0f, -pCamera->fDistance))	// 視点の位置
#define POS_R			(D3DXVECTOR3(0.0f, -20.0f, 0.0f))					// 注視点の位置
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))						// カメラの向き

// グローバル変数
int g_changeTitle;	// タイトル画面に遷移

//======================================================================================
// ランキングの初期化処理
//======================================================================================
void InitRanking(void)
{
	StopVibration();
	StopSound();

	// カメラの初期化処理
	InitCamera();

	// カメラの位置を設定
	Camera* pCamera = GetCamera();
	pCamera->fDistance = DISTANCE;
	pCamera->posV = POS_V;
	pCamera->posVDest = POS_V;
	pCamera->posR = POS_R;
	pCamera->posRDest = POS_R;
	pCamera->vecU = VEC_U;
	pCamera->rot = DEFAULT;
	pCamera->rotDest = DEFAULT;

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
	AutoPlayer* pAutoPlayer = GetAutoPlayer();
	pAutoPlayer->pos.x = 35.0f;
	pAutoPlayer->rot.y = 0.5f;
	SetAutoMotion(MOTIONTYPE_LANDING, false, 0);

	// 飾りの初期化処理
	InitDecoration();

	// ランキングの初期化
	InitRankingNum();

	// ランキングのテキストの初期化
	InitRankingTxt();

	// 飾りを設置
	RankingDecoration();

	PlaySound(BGM_RANKING);

	// カウンターを初期化
	g_changeTitle = RESET_DATA;
}

//======================================================================================
// ランキングの終了処理
//======================================================================================
void UninitRanking(void)
{
	// BGMの停止
	StopSound();

	// ランキングの終了処理
	UnInitRankingNum();

	// ランキングのテキストの終了処理
	UninitRankingTxt();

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
}

//======================================================================================
// ランキングの更新処理
//======================================================================================
void UpdateRanking(void)
{
	FADE fade = GetFade();

	if (fade == FADE_NONE)
	{
		g_changeTitle++;		// タイトル画面に遷移するまでの間隔を計測
		if (g_changeTitle >= SET_TITLE)
		{// モード設定
			SetFade(MODE_TITLE);
		}
		if (GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_START) == true || GetJoypadTrigger(JOYKEY_A) == true)
		{ // Enterキーが押された場合
			// モード設定
			PlaySound(SE_ENTER);
			SetFade(MODE_TITLE);
			SetVibration(10000, 100000, 10);
		}
	}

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

	// ランキングの更新処理
	UpdateRankingNum();

	// ランキングのテキストの更新処理
	UpdateRankingTxt();
}

//======================================================================================
// ランキングの描画処理
//======================================================================================
void DrawRanking(void)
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

	// 飾りの描画処理
	DrawDecoration();

	// ランキングのテキストの描画処理
	DrawRankingTxt();

	// ランキングの描画処理
	DrawRankingNum();
}

//======================================================================================
// ランキングの飾りを設置
//======================================================================================
void RankingDecoration(void)
{
	SetDecoration(D3DXVECTOR3(150.0f,	123.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(150.0f,	93.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_B);
	SetDecoration(D3DXVECTOR3(150.0f,	63.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_C);
	SetDecoration(D3DXVECTOR3(150.0f,	33.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_D);
	SetDecoration(D3DXVECTOR3(150.0f,	3.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(150.0f,	-27.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_F);
	SetDecoration(D3DXVECTOR3(150.0f,	-57.0f,	150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_G);

	SetDecoration(D3DXVECTOR3(-95.0f,	-27.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_H);
	SetDecoration(D3DXVECTOR3(-55.0f,	-27.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_I);
	SetDecoration(D3DXVECTOR3(-15.0f,	-27.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_J);
	SetDecoration(D3DXVECTOR3(35.0f,	-27.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_K);
	SetDecoration(D3DXVECTOR3(75.0f,	-27.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_L);
	SetDecoration(D3DXVECTOR3(115.0f,	-27.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(-95.0f,	-57.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_O);
	SetDecoration(D3DXVECTOR3(-55.0f,	-57.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_P);
	SetDecoration(D3DXVECTOR3(-15.0f,	-57.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_Q);
	SetDecoration(D3DXVECTOR3(35.0f,	-57.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(75.0f,	-57.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_S);
	SetDecoration(D3DXVECTOR3(115.0f,	-57.0f, 150.0f),	D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_T);

	SetDecoration(D3DXVECTOR3(-180.0f, -57.0f, 200.0f), D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_VASE);
	SetDecoration(D3DXVECTOR3(85.0f, -57.0f, 50.0f), D3DXVECTOR3(0.0f, (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST), 0.0f), DECORATIONTYPE_COIN1);

}