//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[title.cpp]
//
//======================================================================================
#include "main.h"
#include "fade.h"
#include "title.h"
#include "shadow.h"
#include "titletext.h"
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
#define NEXT_MODE		(600)		// 次のモードへの遷移時間
#define WIDTH			(650.0f)	// 幅
#define HEIGHT			(370.0f)	// 高さ
#define DISTANCE		(100.0f)	// 視点注視点間の距離
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// xyz0.0f
#define POS_V			(D3DXVECTOR3(0.0f, -50.0f, -pCamera->fDistance))	// 視点の位置
#define POS_R			(D3DXVECTOR3(0.0f, -20.0f, 0.0f))	// 注視点の位置
#define ROT				(D3DXVECTOR3(0.0f, -D3DX_PI / 4, 0.0f))	// カメラのrot
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))			// カメラの向き

// グローバル変数
int g_nModeResult;			// リザルト画面への遷移
bool g_bFade;				// フェード状態を管理

//======================================================================================
// タイトルの初期化処理
//======================================================================================
void InitTitle(void)
{
	g_nModeResult = RESET_DATA;
	g_bFade = false;	// trueで遷移中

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
	pCamera->rot = ROT;
	pCamera->rotDest = ROT;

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
	SetAutoMotion(MOTIONTYPE_MOVE, false, 0);

	// 飾りの初期化処理
	InitDecoration();

	// タイトルUIの表示
	InitTitleText();

	PlaySound(BGM_TITLE);

	// 前回のスコアをクリア
	GetScore(RESET_DATA);

	// タイトル用の飾りを設置
	SetTitleDecoration();
}

//======================================================================================
// タイトルの終了処理
//======================================================================================
void UninitTitle(void)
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

	// タイトルUIの終了処理
	UninitTitleText();
}

//======================================================================================
// タイトルの更新処理
//======================================================================================
void UpdateTitle(void)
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

	// タイトルUIの更新処理
	UpdateTitleText();

	// 影の更新処理
	UpdateShadow();

	// 飾りの更新処理
	UpdateDecoration();

	if (g_bFade == false)	// フェードをしていない場合
	{
		g_nModeResult++;
		if (g_nModeResult >= NEXT_MODE)
		{
			SetFade(MODE_RANKING);
			g_bFade = true;
		}
		else if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_A) == true || GetJoypadTrigger(JOYKEY_START) == true) && fade == FADE_NONE)
		{ // ENTERキー / Aボタン / STARTボタンが押された場合、ゲーム画面に遷移
			PlaySound(SE_ENTER);
			SetVibration(10000, 100000, 10);
			g_nModeResult = RESET_DATA;
			g_bFade = true;

		}
	}
}

//======================================================================================
// タイトルの描画処理
//======================================================================================
void DrawTitle(void)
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

	// タイトルUIの描画処理
	DrawTitleText();
}

//======================================================================================
// タイトルの飾りを設置
//======================================================================================
void SetTitleDecoration(void)
{
	// MASTER_KEY[正面]
	SetDecoration(D3DXVECTOR3(-135.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(-105.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(-75.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_S);
	SetDecoration(D3DXVECTOR3(-45.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_T);
	SetDecoration(D3DXVECTOR3(-15.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(15.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(45.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(75.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_K);
	SetDecoration(D3DXVECTOR3(105.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(135.0f,	-58.0f,		100.0f),	DEFAULT, DECORATIONTYPE_Y);
	
	// MASTER_KEY[左]
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		70.0f),		DEFAULT, DECORATIONTYPE_Y);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		40.0f),		DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		10.0f),		DEFAULT, DECORATIONTYPE_K);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-20.0f),	DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-50.0f),	DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-80.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-110.0f),	DEFAULT, DECORATIONTYPE_T);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-140.0f),	DEFAULT, DECORATIONTYPE_S);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-170.0f),	DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(-175.0f,	-58.0f,		-200.0f),	DEFAULT, DECORATIONTYPE_M);

	// MASTER_KEY[右]
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		70.0f),		DEFAULT, DECORATIONTYPE_M);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		40.0f),		DEFAULT, DECORATIONTYPE_A);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		10.0f),		DEFAULT, DECORATIONTYPE_S);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-20.0f),	DEFAULT, DECORATIONTYPE_T);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-50.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-80.0f),	DEFAULT, DECORATIONTYPE_R);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-110.0f),	DEFAULT, DECORATIONTYPE_SPACE);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-140.0f),	DEFAULT, DECORATIONTYPE_K);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-170.0f),	DEFAULT, DECORATIONTYPE_E);
	SetDecoration(D3DXVECTOR3(175.0f,	-58.0f,		-200.0f),	DEFAULT, DECORATIONTYPE_Y);
	
	// 花瓶
	SetDecoration(D3DXVECTOR3(-200.0f, -58.0f, 200.0f), DEFAULT, DECORATIONTYPE_VASE);
	// 時計
	SetDecoration(D3DXVECTOR3(200.0f, -58.0f, 300.0f), DEFAULT, DECORATIONTYPE_CLOCK);
	// 絵本
	SetDecoration(D3DXVECTOR3(-100.0f, 50.0f, 350.0f), D3DXVECTOR3(-1.0f, 0.0f, 0.0f), DECORATIONTYPE_BOOK);

	// カギ
	SetDecoration(D3DXVECTOR3(-105.0f, -28.0f, 100.0f), DEFAULT, DECORATIONTYPE_REDKEY);
	SetDecoration(D3DXVECTOR3(45.0f, -28.0f, 100.0f), DEFAULT, DECORATIONTYPE_CYANKEY);
	SetDecoration(D3DXVECTOR3(175.0f, -28.0f, 70.0f), DEFAULT, DECORATIONTYPE_COIN1);
	SetDecoration(D3DXVECTOR3(-175.0f, -28.0f, 10.0f), DEFAULT, DECORATIONTYPE_COIN1);
}