//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[tutorial.cpp]
//
//======================================================================================
#include "tutorial.h"
#include "fade.h"
#include "input.h"
#include "sound.h"
#include "result.h"
#include "pause.h"
#include "timer.h"
#include "score.h"
#include "meshfield.h"
#include "decoration.h"
#include "meshwall.h"
#include "meshwall.h"
#include "meshring.h"
#include "player.h"
#include "big_player.h"
#include "key.h"
#include "shadow.h"
#include "block.h"
#include "penwall.h"
#include "glass.h"
#include "goal.h"
#include "coin.h"
#include "effect.h"
#include "particle.h"
#include "color.h"
#include "camera.h"
#include "light.h"
#include "gameui.h"
#include "tutorialwall.h"
#include "debugproc.h"

// チュートリアルの状態
typedef enum
{
	TUTORIALSTATE_NONE = 0,	// 通常状態
	TUTORIALSTATE_START,	// 開始待機状態
	TUTORIALSTATE_MAX
}TUTORIALSTATE;

// チュートリアルの構造体
typedef struct
{
	D3DXVECTOR3 pos;		// 位置
	D3DXCOLOR col;			// 色
	int nCntSize;			// 拡縮を管理
	float fWidth;			// 幅
	float fHeight;			// 高さ
	bool bDisp;				// 表示状態
}Tutorial;

// マクロ定義
#define NUM_TUTORIAL	(1)		// チュートリアルのレイヤー数
#define GAME_START		(60)		// ゲームスタート
#define DISTANCE		(500.0f)	// 視点注視点間の距離
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// xyz0.0f
#define POS_V			(D3DXVECTOR3(0.0f, 200.0f, -pCamera->fDistance))	// 視点の位置
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))			// カメラの向き
#define WIDTH			(650.0f)	// 幅
#define HEIGHT			(370.0f)	// 高さ

// グローバル変数
Tutorial g_aTutoloal[NUM_TUTORIAL];	// チュートリアル構造体
TUTORIALSTATE g_tutorialState;

//======================================================================================
// チュートリアルの初期化処理
//======================================================================================
void InitTutorial(void)
{
	StopVibration();
	StopSound();

	// ポーズの初期化処理
	InitPause();

	// スコアの初期化処理
	InitScore();

	// タイマーの初期化処理
	InitTimer();
	SetTimer(TIMER_STOP);

	// UIの初期化処理
	InitGameUI();

	// カメラの初期化処理
	InitCamera();

	// カメラ情報の設定
	Camera* pCamera = GetCamera();
	pCamera->fDistance = DISTANCE;
	pCamera->posV = POS_V;
	pCamera->posVDest = POS_V;
	pCamera->posR = DEFAULT;
	pCamera->posRDest = DEFAULT;
	pCamera->vecU = VEC_U;
	pCamera->rot = DEFAULT;
	pCamera->rotDest = DEFAULT;

	// ライトの初期化処理
	InitLight();

	// 空の初期化処理
	InitMeshWall();

	// 影の初期化処理
	InitShadow();

	// フィールドの初期化処理
	InitMeshField();

	// 壁の初期化処理
	InitMeshWall();

	// リングの初期化処理
	InitMeshRing();

	// パーティクルの初期化処理
	InitParticle();

	// エフェクトの初期化処理
	InitEffect();

	// 説明の初期化処理
	InitTutorialWall();

	// プレイヤーの初期化処理
	InitPlayer();
	Player* pPlayer = GetPlayer();
	pPlayer->pos.y = -40.0f;
	pPlayer->posOld.y = -40.0f;

	// 巨大化後のプレイヤーの初期化処理
	InitBigPlayer();

	// ブロックの初期化処理
	InitBlock();

	// ペンの壁の初期化処理
	InitPenWall();

	// 飾りの初期化処理
	InitDecoration();

	// コインの初期化処理
	InitCoin();

	// カギの初期化処理
	InitKey();

	// ゴールの初期化処理
	InitGoal();

	// ガラス戸の初期化処理
	InitGlass();

	PlaySound(BGM_TUTORIAL);

	// ステージを配置
	SetTutorialStage();
	g_tutorialState = TUTORIALSTATE_NONE;
}

//======================================================================================
// チュートリアルの終了処理
//======================================================================================
void UninitTutorial(void)
{
	// バイブレーションの停止
	StopVibration();

	// BGMの停止
	StopSound();

	// ブロックの終了処理
	UninitBlock();

	// ペンの壁の終了処理
	UninitPenWall();

	// 飾りの終了処理
	UninitDecoration();

	// コインの終了処理
	UninitCoin();

	// ガラス戸の終了処理
	UninitGlass();

	// カギの終了処理
	UninitKey();

	// ゴールの終了処理
	UninitGoal();

	// プレイヤーの終了処理
	UninitPlayer();

	// 巨大化後のプレイヤーの終了処理
	UninitBigPlayer();

	// パーティクルの終了処理
	UninitParticle();

	// エフェクトの終了処理
	UninitEffect();

	// 空の終了処理
	UninitMeshWall();

	// 壁の終了処理
	UninitMeshWall();

	// リングの終了処理
	UninitMeshRing();

	// フィールドの終了処理
	UninitMeshField();

	// 影の終了処理
	UninitShadow();

	// 説明の終了処理
	UninitTutorialWall();

	// ライトの終了処理
	UninitLight();

	// カメラの終了処理
	UninitCamera();

	// ポーズの終了処理
	UninitPause();

	// タイマーの終了処理
	UninitTimer();

	// スコアの終了処理
	UninitScore();

	// UIの終了処理
	UninitGameUI();
}

//======================================================================================
// チュートリアルの更新処理
//======================================================================================
void UpdateTutorial(void)
{
	// 現在のフェードの状態を管理
	FADE fade = GetFade();

	// カメラの更新処理
	UpdateCamera();

	// ライトの更新処理
	UpdateLight();

	// ライトの更新処理
	UpdateLight();

	// 空の更新処理
	UpdateMeshWall();

	// フィールドの更新処理
	UpdateMeshField();

	// リングの更新処理
	UpdateMeshRing();

	// 壁の更新処理
	UpdateMeshWall();

	// パーティクルの更新処理
	UpdateParticle();

	// エフェクトの更新処理
	UpdateEffect();

	// プレイヤーの更新処理
	UpdatePlayer();

	// 巨大化後のプレイヤーの更新処理
	UpdateBigPlayer();

	// ブロックの更新処理
	UpdateBlock();

	// ペンの壁の更新処理
	UpdatePenWall();

	// 飾りの更新処理
	UpdateDecoration();

	// カギの更新処理
	UpdateKey();

	// ゴールの更新処理
	UpdateGoal();

	// コインの更新処理
	UpdateCoin();

	// ガラス戸の更新処理
	UpdateGlass();

	// 影の更新処理
	UpdateShadow();

	// 説明の更新処理
	UpdateTutorialWall();

	// スコアの更新処理
	UpdateScore();

	// タイマーの更新処理
	UpdateTimer();

	// UIの更新処理
	UpdateGameUI();

	if (fade == FADE_NONE && g_tutorialState == TUTORIALSTATE_NONE)
	{
		if (fade == FADE_NONE)	// フェードをしていない場合
		{
			if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_START) == true) && fade == FADE_NONE)
			{ // ENTERキー / Aボタン / STARTボタンが押された場合、ゲーム画面に遷移
				PlaySound(SE_ENTER);
				SetFade(MODE_GAME);
				SetVibration(10000, 100000, 10);
			}
		}
	}
	
}

//======================================================================================
// チュートリアルの描画処理
//======================================================================================
void DrawTutorial(void)
{
	// カメラの設定
	SetCamera();

	// 空の描画処理
	DrawMeshWall();

	// フィールドの描画処理
	DrawMeshField();

	// 壁の描画処理
	DrawMeshWall();

	// カギの描画処理
	DrawKey();

	// モデルの描画処理
	DrawPlayer();

	// 巨大化後のプレイヤーの描画処理
	DrawBigPlayer();

	// パーティクルの描画処理
	DrawParticle();

	// コインの描画処理
	DrawCoin();

	// ブロックの更新処理
	DrawBlock();

	// 飾りの描画処理
	DrawDecoration();

	// ゴールの描画処理
	DrawGoal();

	// 影の描画処理
	DrawShadow();

	// エフェクトの描画処理
	DrawEffect();

	// リングの描画処理
	DrawMeshRing();

	// ペンの壁の描画処理
	DrawPenWall();

	// ガラス戸の描画処理
	DrawGlass();

	// 説明の描画処理
	DrawTutorialWall();

	// ゲームUIの描画処理
	DrawGameUI();

	// スコアの描画処理
	DrawScore();

	// タイマーの描画処理
	DrawTimer();
}

//======================================================================================
// チュートリアル用のステージを配置
//======================================================================================
void SetTutorialStage(void)
{
	float fPenHeight0 = -46.0f;

	// ブロックの配置
	SetPenWall(D3DXVECTOR3(15.0f, fPenHeight0, 30.0f), DEFAULT, PENWALLTYPE_WALLGREEN0);
	SetPenWall(D3DXVECTOR3(100.0f, fPenHeight0, 30.0f), DEFAULT, PENWALLTYPE_WALLRED0);
	SetBlock(D3DXVECTOR3(100.0f, 10.0f, 60.0f), DEFAULT, BLOCKTYPE_TOYYELLOW);
	SetBlock(D3DXVECTOR3(20.0f, 30.0f, 110.0f), DEFAULT, BLOCKTYPE_TOYBLUE);
	SetBlock(D3DXVECTOR3(-110.0f, 80.0f, 0.0f), DEFAULT, BLOCKTYPE_TOYORANGE);
	SetBlock(D3DXVECTOR3(-97.5f, 60.0f, 92.5), DEFAULT, BLOCKTYPE_STICKYNOTE);
	SetBlock(D3DXVECTOR3(-140.0f, fPenHeight0, 90.0f), DEFAULT, BLOCKTYPE_WALLBLACK1);
	SetPenWall(D3DXVECTOR3(-100.0f, fPenHeight0, 50.0f), DEFAULT, PENWALLTYPE_WALLGREEN0);
	SetBlock(D3DXVECTOR3(-100.0f, fPenHeight0, 135.0f), DEFAULT, BLOCKTYPE_WALLBLACK0);
	SetPenWall(D3DXVECTOR3(-55.0f, fPenHeight0, 90.0f), DEFAULT, PENWALLTYPE_WALLRED1);
	SetPenWall(D3DXVECTOR3(-140.0f, fPenHeight0, -90.0f), DEFAULT, PENWALLTYPE_WALLRED1);
	SetPenWall(D3DXVECTOR3(-100.0f, fPenHeight0, -140.0f), DEFAULT, PENWALLTYPE_WALLRED0);
	SetPenWall(D3DXVECTOR3(55.0f, fPenHeight0, -90.0f), DEFAULT, PENWALLTYPE_WALLCYAN1);
	SetPenWall(D3DXVECTOR3(100.0f, fPenHeight0, -50.0f), DEFAULT, PENWALLTYPE_WALLCYAN0);
	SetBlock(D3DXVECTOR3(140.0f, fPenHeight0, -90.0f), DEFAULT, BLOCKTYPE_WALLBLACK1);
	SetBlock(D3DXVECTOR3(100.0f, fPenHeight0, -140.0f), DEFAULT, BLOCKTYPE_WALLBLACK0);

	// 基礎ブロック
	SetBlock(D3DXVECTOR3(0.0f, -53.0f, 0.0f), DEFAULT, BLOCKTYPE_BOOK000);

	// カギの配置
	SetKey(D3DXVECTOR3(20.0f, -12.0f, -100.0f), DEFAULT, KEYTYPE_RED);
	SetKey(D3DXVECTOR3(-120.0f, -12.0f, -115.0f), DEFAULT, KEYTYPE_GREEN);
	SetKey(D3DXVECTOR3(-100.0f, -12.0f, 100.0f), DEFAULT, KEYTYPE_CYAN);

	// コインの配置
	SetCoin(D3DXVECTOR3(100.0f, -12.0f, -95.0f), DEFAULT, COINTYPE_27);
	SetCoin(D3DXVECTOR3(100.0f, 20.0f, 60.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(0.0f, 30.0f, 110.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(40.0f, 30.0f, 110.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-97.5f, 60.0f, 92.5), DEFAULT, COINTYPE_27);
	SetCoin(D3DXVECTOR3(-110.0f, 80.0f, 0.0f), DEFAULT, COINTYPE_ONE);


	// 外箱の描画
	SetGlass(D3DXVECTOR3(0.0f, -80.0f, 160.0f), DEFAULT, GLASSTYPE_000);
	SetGlass(D3DXVECTOR3(0.0f, -80.0f, -160.0f), DEFAULT, GLASSTYPE_000);
	SetGlass(D3DXVECTOR3(-160.0f, -80.0f, 0.0f), DEFAULT, GLASSTYPE_001);
	SetGlass(D3DXVECTOR3(160.0f, -80.0f, 0.0f), DEFAULT, GLASSTYPE_001);
	SetGlass(D3DXVECTOR3(0.0f, 220.0f, 0.0f), DEFAULT, GLASSTYPE_002);

	// 飾りの設置
	SetCredit();
}
