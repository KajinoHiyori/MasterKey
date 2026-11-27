//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[game.cpp]
// 
//======================================================================================
#include "game.h"
#include "fade.h"
#include "input.h"
#include "sound.h"
#include "result.h"
#include "pause.h"
#include "timer.h"
#include "score.h"
#include "meshfield.h"
#include "meshwall.h"
#include "meshring.h"
#include "player.h"
#include "big_player.h"
#include "key.h"
#include "shadow.h"
#include "block.h"
#include "decoration.h"
#include "penwall.h"
#include "glass.h"
#include "goal.h"
#include "coin.h"
#include "effect.h"
#include "particle.h"
#include "color.h"
#include "camera.h"
#include "light.h"
#include "ranking_num.h"
#include "gameui.h"
#include "debugproc.h"

// マクロ定義
#define VIBRATION_POWER	(500)		// バイブレーションの強度
#define VIBRATION_TIME	(10)		// バイブレーションの継続時間
#define DISTANCE		(500.0f)	// 視点注視点間の距離
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))						// xyz0.0f
#define POS_V			(D3DXVECTOR3(0.0f, 200.0f, -pCamera->fDistance))	// 視点の位置
#define VEC_U			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))						// カメラの向き

// グローバル変数
GAMESTATE g_gameState = GAMESTATE_NONE;	// ゲームの状態
ENDING g_ending;	// ゲーム終了状態
int g_nCounterGameState = 100;	// 状態管理カウンター
bool g_bPause = false;	// ポーズ状態のon/offを切り替え
bool g_bDisp = true;	// ポーズの表示を切り替え	

//======================================================================================
// ゲーム画面の初期化処理
//======================================================================================
void InitGame(void)
{
	StopVibration();
	StopSound();

	// ポーズの初期化処理
	InitPause();

	// スコアの初期化処理
	InitScore();

	// 前回のスコアをクリア
	GetScore(RESET_DATA);

	// タイマーの初期化処理
	InitTimer();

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

	// 壁の初期化処理
	InitMeshWall();

	// 影の初期化処理
	InitShadow();

	// フィールドの初期化処理
	InitMeshField();

	// リングの初期化処理
	InitMeshRing();

	// パーティクルの初期化処理
	InitParticle();

	// エフェクトの初期化処理
	InitEffect();

	// プレイヤーの初期化処理
	InitPlayer();

	// 巨大化後のプレイヤーの初期化処理
	InitBigPlayer();

	// ブロックの初期化処理
	InitBlock();

	// 飾りの初期化処理
	InitDecoration();

	// ペンの壁の初期化処理
	InitPenWall();

	// コインの初期化処理
	InitCoin();

	// カギの初期化処理
	InitKey();

	// ゴールの初期化処理
	InitGoal();

	// ガラス戸の初期化処理
	InitGlass();

	g_gameState = GAMESTATE_NORMAL;		// 通常状態に設定
	g_nCounterGameState = RESET_DATA;	// 遷移間隔カウンターの初期化
	g_ending = ENDING_NONE;				// ゲーム終了状態の初期化
	g_bPause = false;	// ポーズ状態の解除
	g_bDisp = true;		// ポーズ状態の表示

	// ステージの用意
	SetStage();

	// BGMの再生
	PlaySound(BGM_GAME);

	// バイブレーションの停止
	StopVibration();
}
	
//======================================================================================
// ゲーム画面の終了処理
//======================================================================================
void UninitGame(void)
{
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

	// 壁の終了処理
	UninitMeshWall();

	// リングの終了処理
	UninitMeshRing();

	// フィールドの終了処理
	UninitMeshField();

	// 影の終了処理
	UninitShadow();

	// バイブレーションの停止
	StopVibration();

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
// ゲーム画面の更新処理
//======================================================================================
void UpdateGame(void)
{
	FADE fade = GetFade();
	Goal* pGoal = GetGoal();
	int nTimer = GetNowTime();
	TIMER timer = GetTimer();

	// 状態管理カウンターを減算
	g_nCounterGameState--;

	// ポーズ機能
	if ((GetKeyboardTrigger(DIK_P) == true || GetJoypadTrigger(JOYKEY_START) == true) && g_gameState != GAMESTATE_END)
	{
		PlaySound(SE_ENTER);
		SetVibration(VIBRATION_POWER, VIBRATION_POWER, VIBRATION_TIME);
		SetPause(PAUSE_MENU_CONTINUE);
		g_bPause = g_bPause ? false : true;
	}
	// ポーズの表示非表示
	if (g_bPause == true && GetKeyboardTrigger(DIK_F4) == true)
	{
		g_bDisp = g_bDisp ? false : true;
	}

	// カメラの更新処理
	UpdateCamera();

	// ライトの更新処理
	UpdateLight();

	// 各種更新処理
	if (g_bPause == true)
	{
		// ポーズの更新処理
		UpdatePause();
	}
	else if (g_bPause == false)
	{
		// ライトの更新処理
		UpdateLight();

		// 壁の更新処理
		UpdateMeshWall();

		// フィールドの更新処理
		UpdateMeshField();

		// リングの更新処理
		UpdateMeshRing();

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

		// 飾りの更新処理
		UpdateDecoration();

		// ペンの壁の更新処理
		UpdatePenWall();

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

		// スコアの更新処理
		UpdateScore();

		// タイマーの更新処理
		UpdateTimer();

		// UIの更新処理
		UpdateGameUI();
	}

	// ゲーム終了条件
	if (pGoal->state == GOALSTATE_GOAL)	// ゴール直後の場合、一時的にタイマーを止める
	{
		SetTimer(TIMER_STOP);
		g_ending = ENDING_CLEAR;
	}

	if (nTimer <= RESET_DATA && fade == FADE_NONE && g_ending == ENDING_CLEAR)	// ボーナスタイム終了
	{
		SetTimer(TIMER_STOP);
		SetFade(MODE_RESULT);
	}
	else if (nTimer <= RESET_DATA && fade == FADE_NONE)	// ゲームオーバー
	{
		g_ending = ENDING_FAILD;
		SetTimer(TIMER_STOP);
		SetFade(MODE_RESULT);
	}
	fade = GetFade();

	if (pGoal->state == GOALSTATE_END && g_gameState != GAMESTATE_END && timer == TIMER_STOP && fade == FADE_NONE)	// ゲームクリアでボーナスタイム+11
	{
		SetTimer(TIMER_OPERATION);
		AddTime(11);
		StopSound(BGM_GAME);
		PlaySound(BGM_COINRUSH);
		PlaySound(SE_ADDTIME);
	}

#ifdef _DEBUG
	if (GetKeyboardTrigger(DIK_TAB) == true && g_gameState != GAMESTATE_END)	// tabキーでゲームオーバー
	{
		g_ending = ENDING_FAILD;
		SetGameState(GAMESTATE_END, 60);
	}
	else if (GetKeyboardTrigger(DIK_LSHIFT) == true && g_gameState != GAMESTATE_END)	// Lshiftでゲームクリア
	{
		g_ending = ENDING_CLEAR;
		SetGameState(GAMESTATE_END, 60);
	}
#endif

	if (g_nCounterGameState <= RESET_DATA && g_gameState == GAMESTATE_END && fade == FADE_NONE)	// 次のモードに遷移
	{
		SetFade(MODE_RESULT);
	}
	if (g_gameState == GAMESTATE_END)
	{
		PrintDebugProc("%s : %d", "遷移間隔", g_nCounterGameState);
	}

	Player* pPlayer = GetPlayer();
	PrintDebugProc("%s : %d", "現在のモーション", pPlayer->motionType);
}

//======================================================================================
// ゲーム画面の描画処理
//======================================================================================
void DrawGame(void)
{		
	// カメラの設定
	SetCamera();

	// 壁の描画処理
	DrawMeshWall();

	// フィールドの描画処理
	DrawMeshField();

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

	// スコアの描画処理
	DrawScore();

	// タイマーの描画処理
	DrawTimer();

	// UIの描画処理
	DrawGameUI();

	// ポーズの描画処理
	if (g_bPause == true && g_bDisp == true)
	{
		DrawPause();
	}

}

//======================================================================================
// ポーズ状態の変更
//======================================================================================
void SetEnablePause(bool bPause)
{
	g_bPause = bPause;
}

//======================================================================================
// ゲーム状態の設定
//======================================================================================
void SetGameState(GAMESTATE state, int nCounter)
{
	g_gameState = state;
	g_nCounterGameState = nCounter;
}

//======================================================================================
// ゲーム状態の取得
//======================================================================================
GAMESTATE GetGameState(void)
{
	return g_gameState;
}

//======================================================================================
// ブロック/アイテムの設置
//======================================================================================
void SetStage(void)
{
	float fPenHeight0 = -46.0f;
	float fPenHeight1 = 60.0f;
	float fToyHeight = 8.0f;
	float fToyHeight1 = 68.0f;
	float fToyHeight2 = 100.0f;
	float fKeyHeight = -12.0f;

	// ゴールの配置
	SetGoal(D3DXVECTOR3(0.0f, 170.0f, 0.0f));

	// ブロックの配置
	// ゴール近辺
	SetBlock(D3DXVECTOR3(0.0f, 110.0f, 0.0f), DEFAULT, BLOCKTYPE_GOAL);

	// Redkeyの置き場所
	SetBlock(D3DXVECTOR3(-40.0f, fToyHeight1, -140.0f), DEFAULT, BLOCKTYPE_TOYBLUE);

	// Redkeyからのご褒美
	SetBlock(D3DXVECTOR3(-130.0f, 100.0f, -130.0f), DEFAULT, BLOCKTYPE_TOYYELLOW);

	// コインエリアへの足場	
	SetBlock(D3DXVECTOR3(-100.0f, 100.0f, 135.0f), DEFAULT, BLOCKTYPE_TOYBLUE);
	SetBlock(D3DXVECTOR3(20.0f, 80.0f, 135.0f), DEFAULT, BLOCKTYPE_TOYBLUE);

	// ゴール直下付箋
	SetBlock(D3DXVECTOR3(0.0f, 20.0f, 0.0f), DEFAULT, BLOCKTYPE_STICKYNOTE);

	// Cyankeyへの足場
	SetBlock(D3DXVECTOR3(-130.0f, fToyHeight, -115.0f), DEFAULT, BLOCKTYPE_TOYORANGE);
	SetBlock(D3DXVECTOR3(-130.0f, 65.0f, -22.0f), DEFAULT, BLOCKTYPE_TOYORANGE);

	// Cyankey置き場所
	SetBlock(D3DXVECTOR3(-110.0f, fToyHeight1, 60.0f), DEFAULT, BLOCKTYPE_TOYBLUE);
	SetBlock(D3DXVECTOR3(-130.0f, fToyHeight, 130.0f), DEFAULT, BLOCKTYPE_TOYYELLOW);
	SetPenWall(D3DXVECTOR3(-60.0f, fPenHeight0, 110.0f), DEFAULT, PENWALLTYPE_WALLRED1);
	SetPenWall(D3DXVECTOR3(-110.0f, fPenHeight0, 70.0f), DEFAULT, PENWALLTYPE_WALLCYAN0);

	// 付箋/コインエリアへの足場
	SetBlock(D3DXVECTOR3(80.0f, fToyHeight, 20.0f), DEFAULT, BLOCKTYPE_TOYYELLOW);

	// コインエリア上部
	SetBlock(D3DXVECTOR3(120.0f, fToyHeight1, 125.0f), DEFAULT, BLOCKTYPE_TOYORANGE);
	SetBlock(D3DXVECTOR3(120.0f, fToyHeight2, 5.0f), DEFAULT, BLOCKTYPE_TOYORANGE);

	// コインエリア
	SetBlock(D3DXVECTOR3(80.0f, 5.0f, 120.0f), DEFAULT, BLOCKTYPE_TOYYELLOW);
	SetBlock(D3DXVECTOR3(100.0f, fPenHeight0, 70.0f), DEFAULT, BLOCKTYPE_WALLBLACK0);
	SetPenWall(D3DXVECTOR3(60.0f, fPenHeight0, 110.0f), DEFAULT, PENWALLTYPE_WALLCYAN1);

	// Greenkey直上
	SetBlock(D3DXVECTOR3(100.0f, 70.0f, -105.0f), DEFAULT, BLOCKTYPE_STICKYNOTE);

	//Greenkey置き場所
	SetBlock(D3DXVECTOR3(30.0f, fToyHeight, -130.0f), DEFAULT, BLOCKTYPE_TOYYELLOW);
	SetPenWall(D3DXVECTOR3(100.0f, fPenHeight0, -70.0f), DEFAULT, PENWALLTYPE_WALLGREEN0);
	SetPenWall(D3DXVECTOR3(60.0f, fPenHeight0, -110.0f), DEFAULT, PENWALLTYPE_WALLRED1);

	// 基礎ブロック
	SetBlock(D3DXVECTOR3(0.0f, -53.0f, 0.0f), DEFAULT, BLOCKTYPE_BOOK000);

	// カギの配置
	SetKey(D3DXVECTOR3(-40.0f, fToyHeight1 + 20.0f, -140.0f), DEFAULT, KEYTYPE_RED);
	SetKey(D3DXVECTOR3(90.0f, fKeyHeight, -90.0f), DEFAULT, KEYTYPE_GREEN);
	SetKey(D3DXVECTOR3(-100.0f, fKeyHeight, 100.0f), DEFAULT, KEYTYPE_CYAN);

	// コインの配置
	SetCoin(D3DXVECTOR3(-20.0f, fToyHeight1, -140.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-60.0f, fToyHeight1, -140.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-17.0f, 130.0f, 0.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-51.0f, 130.0f, 0.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(17.0f, 130.0f, 0.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(51.0f, 130.0f, 0.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-130.0f, 120.0f, -130.0f), DEFAULT, COINTYPE_27);
	SetCoin(D3DXVECTOR3(-120.0f, 110.0f, 135.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-80.0f, 110.0f, 135.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(40.0f, 110.0f, 135.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(0.0f, 110.0f, 135.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-130.0f, fToyHeight + 10.0f, -115.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-130.0f, 75.0f, -22.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-130.0f, fToyHeight1 + 10.0f, 60.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, fToyHeight1 + 10.0f, 60.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-130.0f, fToyHeight + 10.0f, 130.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(80.0f, fToyHeight + 10.0f, 20.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(120.0f, fToyHeight1 + 10.0f, 125.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(120.0f, fToyHeight2 + 10.0f, 5.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(80.0f, 15.0f, 120.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(100.0f, 80.0f, -105.0f), DEFAULT, COINTYPE_27);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, -105.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, -85.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, -65.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, -45.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, -25.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, -5.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-90.0f, -10.0f, 25.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-120.0f, -10.0f, -5.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(-60.0f,	 -10.0f, -5.0f), DEFAULT, COINTYPE_ONE);
	SetCoin(D3DXVECTOR3(0.0f, -20.0f, 0.0f), DEFAULT, COINTYPE_27);
	SetCoin(D3DXVECTOR3(100.0f, -40.0f, 110.0f), DEFAULT, COINTYPE_27);

	// 外箱の描画
	SetGlass(D3DXVECTOR3(0.0f, -80.0f, 160.0f), DEFAULT, GLASSTYPE_000);
	SetGlass(D3DXVECTOR3(0.0f, -80.0f, -160.0f), DEFAULT, GLASSTYPE_000);
	SetGlass(D3DXVECTOR3(-160.0f, -80.0f, 0.0f), DEFAULT, GLASSTYPE_001);
	SetGlass(D3DXVECTOR3(160.0f, -80.0f, 0.0f), DEFAULT, GLASSTYPE_001);
	SetGlass(D3DXVECTOR3(0.0f, 220.0f, 0.0f), DEFAULT, GLASSTYPE_002);

	// クレジット[飾り]の設置
	SetCredit();
}

//======================================================================================
// エンディング状態の取得
//======================================================================================
ENDING GetEnding(void)
{
	return g_ending;
}
