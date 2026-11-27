//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[auto_player.cpp]
//
//======================================================================================
#include "main.h"
#include "auto_player.h"
#include "shadow.h"
#include "meshfield.h"
#include "block.h"
#include "color.h"
#include "debugproc.h"
#include "calculation.h"

// マクロ定義
#define SHADOW			(10.0f)							// 影の大きさ
#define MOVE_NEUTRAL	(10)							// 移動と待機のモーションブレンド
#define GRAVITY			(0.75f)							// 重力
#define INERTIA_JUMP	(0.1f)							// 慣性(ジャンプ)
#define POS				(D3DXVECTOR3(0.0f, -50.0f, 0.0f))				// オートプレイヤーの位置
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN			(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// オートプレイヤーの大きさの初期化値(最小)
#define VTX_MAX			(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// オートプレイヤーの大きさの初期化値(最大)

// グローバル変数
AutoPlayer g_AutoPlayer;	// オートプレイヤーの情報を格納

// モデルの読み込み
const char* c_apFilenameAutoModel[MAX_MODEL] =
{
	"data\\MODEL\\player\\00_body.x",	// 胴体[0]
	"data\\MODEL\\player\\01_Larm.x",	// 左腕[1]
	"data\\MODEL\\player\\02_Rarm.x",	// 右腕[2]
	"data\\MODEL\\player\\03_Lfoot.x",	// 左足[3]
	"data\\MODEL\\player\\04_Rfoot.x",	// 右足[4]
};

// キー情報
static KEY_INFO g_aKeyNeutral[]	// 待機モーション[0]
{
	// KEY0
	{28,	// 再生フレーム
	{{0.00f,  0.60f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.69f,  0.00f, -0.79f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.69f,  0.00f,  0.79f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY1
	{28,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f, -0.79f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f,  0.79f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}}	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyTitle[]	// タイトルモーション[1]
{
	// KEY0
	{28,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.19f,  0.00f,  0.00f,},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.63f,  0.00f, -0.88f,},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.16f,  0.00f, -1.16f,},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f,},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f,}}},	// パーツ4

	 // KEY1
	{28,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.19f,  0.44f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-1.32f,  0.00f, -0.88f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.91f,  0.00f, -1.13f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.03f, -0.69f,  0.19f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.41f,  0.00f,  0.00f}}},	// パーツ4

	// KEY2
	{28,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.19f,  0.00f,  0.00f,},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.63f,  0.00f, -0.88f,},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.16f,  0.00f, -1.16f,},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f,},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f,}}},	// パーツ4

	  // KEY3
	{28,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.19f, -0.44f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-1.32f,  0.00f, -0.88f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.91f,  0.00f, -1.45f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.03f, -0.69f,  0.19f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.41f,  0.00f,  0.00f}}},	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyClear[]	// ゲームクリアモーション[2]
{
	// KEY0
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.25f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 1.76f,  0.00f, -1.45f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 1.76f,  0.00f,  1.45f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.31f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.31f,  0.00f,  0.00f}}},	// パーツ4

	// KEY1
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.31f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 1.92f,  0.00f, -1.45f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 1.92f,  0.00f,  1.45f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.31f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.31f,  0.00f,  0.00f}}},	// パーツ4

	// KEY2
	{40,	// 再生フレーム
	{{0.00f,  57.60f,  0.00f,	 0.28f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.92f,  0.00f, -0.85f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 2.92f,  0.00f,  0.85f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.75f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.57f,  0.00f,  0.00f}}},	// パーツ4

	// KEY3
	{30,	// 再生フレーム
	{{0.00f,  74.70f,  0.00f,	-3.02f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.92f,  0.00f, -0.85f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 2.92f,  0.00f,  0.85f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 1.38f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.94f,  0.00f,  0.00f}}},	// パーツ4

	// KEY4
	{30,	// 再生フレーム
	{{0.00f,  74.70f,  0.00f,	-0.63f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.92f,  0.00f, -0.85f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 2.92f,  0.00f,  0.85f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.60f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.94f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY5
	{30,	// 再生フレーム
	{{0.00f,  43.90f,  0.00f,	 0.19f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.92f,  0.00f, -0.85f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 2.92f,  0.00f,  0.85f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 1.04f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 1.04f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY6
	{30,	// 再生フレーム
	{{0.00f,  17.10f,  0.00f,	 0.28f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.92f,  0.00f, -0.85f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 2.92f,  0.00f,  0.85f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY7
	{30,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.06f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-1.51f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.41f,  0.00f, -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.10f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.13f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY8
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.15f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.36f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-2.10f,  0.00f, -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.13f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.13f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY9
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.13f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.94f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f, -0.82f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY10
	{60,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.19f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.94f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f, -0.82f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f}}},	// パーツ4
};


// キー情報
static KEY_INFO g_aKeyOver[]	// ゲームオーバーモーション[3]
{
	// KEY0
	{40,	// 再生フレーム
	{{0.00f, -9.30f,  0.00f,	-1.57f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.32f,  0.00f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.32f,  0.00f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.94f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.97f,  0.00f,  0.00f}}},	// パーツ4

	// KEY1
	{40,	// 再生フレーム
	{{0.00f, -9.30f,  0.00f,	-1.57f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.32f, -0.35f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.32f, -0.41f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 1.10f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.72f,  0.00f,  0.00f}}},	// パーツ4

	// KEY2
	{40,	// 再生フレーム
	{{0.00f, -9.30f,  0.00f,	-1.57f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.32f,  0.00f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.32f,  0.00f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.94f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.97f,  0.00f,  0.00f}}},	// パーツ4

	// KEY3
	{40,	// 再生フレーム
	{{0.00f, -9.30f,  0.00f,	-1.57f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.32f,  0.41f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.32f,  0.35f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.72f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 1.10f,  0.00f,  0.00f}}},	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyResult[]	// リザルトモーション[4]
{
	// KEY0
	{21,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.28f,  0.00f, -0.25f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.53f, -0.00f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.66f,  0.72f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.28f,  0.00f,  0.25f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.66f,  0.00f,  0.25f}}},	// パーツ4

	// KEY1
	{21,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.06f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.57f, -0.00f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.16f,  0.00f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.06f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.06f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY0
	{21,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.28f,  0.00f,  0.25f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f, -0.66f, -0.72f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -0.94f,  0.00f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.66f,  0.00f, -0.25f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.28f,  0.00f, -0.25f}}},	// パーツ4

	 // KEY3
	{21,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.06f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.57f, -0.00f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.16f,  0.00f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.06f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.06f,  0.00f,  0.00f}}},	// パーツ4
};

//======================================================================================
// オートプレイヤーの初期化処理
//======================================================================================
void InitAutoPlayer(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;			// マテリアルへのポインタ
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ

	// モーションの初期化処理
	InitAutoMotion();

	// 初期化
	g_AutoPlayer.pos			= POS;			// 位置
	g_AutoPlayer.posOld			= DEFAULT;		// 前回の位置
	g_AutoPlayer.move			= DEFAULT;		// 移動量
	g_AutoPlayer.rot			= DEFAULT;		// 向き
	g_AutoPlayer.rotDest		= DEFAULT;		// 目的の向き
	g_AutoPlayer.nIdxShadow		= -1;			// 影のインデックス(NULL)

	g_AutoPlayer.nNumMotion		= MOTIONTYPE_MAX;												// モーションの総数を設定
	g_AutoPlayer.motionType		= MOTIONTYPE_NEUTRAL;											// 現在のモーション(待機)
	g_AutoPlayer.bLoopMotion	= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].bLoop;		// モーションのループを管理
	g_AutoPlayer.nNumKey		= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].nNumKey;	// キーの総数
	g_AutoPlayer.nKey			= RESET_DATA;													// 現在実行されているキー
	g_AutoPlayer.nCounterMotion	= RESET_DATA;													// キーモーションカウンター
	g_AutoPlayer.nNumModel		= MAX_MODEL;													// モデル数

	g_AutoPlayer.bFinishMotion			= false;				// モーションが終了していない
	g_AutoPlayer.bBlendMotion			= false;				// ブレンドモーションを行わない
	g_AutoPlayer.motionTypeBlend		= MOTIONTYPE_NEUTRAL;	// ブレンドモーションの種類
	g_AutoPlayer.bLoopMotionBlend		= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].bLoop;		// ブレンドモーションのループを管理
	g_AutoPlayer.nNumKeyBlend			= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].nNumKey;	// ブレンドモーションのキー総数
	g_AutoPlayer.nKeyBlend				= RESET_DATA;	// ブレンドモーションの実行されているキー
	g_AutoPlayer.nCounterMotionBlend	= RESET_DATA;	// ブレンドモーションキーカウンター
	g_AutoPlayer.nFrameBlend			= RESET_DATA;	// 何フレームかけてブレンドモーションを行うか
	g_AutoPlayer.nCounterBlend			= RESET_DATA;	// ブレンドカウンター

	for (int nCntModel = RESET_DATA; nCntModel < MAX_MODEL; nCntModel++)
	{
		// Xファイルの読み込み
		D3DXLoadMeshFromX(c_apFilenameAutoModel[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_AutoPlayer.aModel[nCntModel].pBuffMat, NULL, &g_AutoPlayer.aModel[nCntModel].dwNumMat, &g_AutoPlayer.aModel[nCntModel].pMesh);
	
		// 頂点数を取得
		nNumVtx = g_AutoPlayer.aModel[nCntModel].pMesh->GetNumVertices();
		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_AutoPlayer.aModel[nCntModel].pMesh->GetFVF());
	
		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_AutoPlayer.aModel[nCntModel].pBuffMat->GetBufferPointer();

		for (int nCntMat = RESET_DATA; nCntMat < (int)g_AutoPlayer.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				// テクスチャの読み込み
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_AutoPlayer.aModel[nCntModel].apTexture[nCntMat]);
			}
		}
	
	}

	// プレイヤーのオフセット情報を設定
	SetAutoPlayerOffset();

	// 影のIDを設定
	g_AutoPlayer.nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, SHADOW, SHADOW);
}

//======================================================================================
// オートプレイヤーの終了処理
//======================================================================================
void UninitAutoPlayer(void)
{
	for (int nCntModel = RESET_DATA; nCntModel < g_AutoPlayer.nNumModel; nCntModel++)
	{
		// メッシュの破棄
		if (g_AutoPlayer.aModel[nCntModel].pMesh != NULL)
		{
			g_AutoPlayer.aModel[nCntModel].pMesh->Release();
			g_AutoPlayer.aModel[nCntModel].pMesh = NULL;
		}

		// テクスチャの破棄
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_AutoPlayer.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_AutoPlayer.aModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_AutoPlayer.aModel[nCntModel].apTexture[nCntMat]->Release();
				g_AutoPlayer.aModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}

		// マテリアルの破棄
		if (g_AutoPlayer.aModel[nCntModel].pBuffMat != NULL)
		{
			g_AutoPlayer.aModel[nCntModel].pBuffMat->Release();
			g_AutoPlayer.aModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// オートプレイヤーの更新処理
//======================================================================================
void UpdateAutoPlayer(void)
{
	MeshField* pMeshField = GetMeshField();

	// 重力
	g_AutoPlayer.move.y -= GRAVITY;

	// 位置の更新
	g_AutoPlayer.pos += g_AutoPlayer.move;

	// 移動量を更新
	g_AutoPlayer.move.y += (0.0f - g_AutoPlayer.move.y) * INERTIA_JUMP;

	// 最低高度に到達したとき
	if (g_AutoPlayer.pos.y< pMeshField->pos.y )	
	{
		g_AutoPlayer.pos.y = pMeshField->pos.y;
		g_AutoPlayer.move.y = RESET_DATA;
	}

	// モーションの更新
	UpdateAutoMotion();

	// オブジェクトとの距離を指定
	float fHeight = DistanceShadow(&g_AutoPlayer.pos, DEFAULT, DEFAULT);

	// 影の位置を更新
	SetPositionShadow(g_AutoPlayer.nIdxShadow, D3DXVECTOR3(g_AutoPlayer.pos.x, fHeight, g_AutoPlayer.pos.z));
}

//======================================================================================
// オートプレイヤーの描画処理
//======================================================================================
void DrawAutoPlayer(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;				// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ

	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&g_AutoPlayer.mtxWorld);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, g_AutoPlayer.rot.y, g_AutoPlayer.rot.x, g_AutoPlayer.rot.z);
	D3DXMatrixMultiply(&g_AutoPlayer.mtxWorld, &g_AutoPlayer.mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, g_AutoPlayer.pos.x, g_AutoPlayer.pos.y, g_AutoPlayer.pos.z);
	D3DXMatrixMultiply(&g_AutoPlayer.mtxWorld, &g_AutoPlayer.mtxWorld, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &g_AutoPlayer.mtxWorld);

	// 現在のマテリアルを取得
	pDevice->GetMaterial(&matDef);
	
	for (int nCntModel = RESET_DATA; nCntModel < g_AutoPlayer.nNumModel; nCntModel++)
	{
		D3DXMATRIX	mtxRotModel, mtxTransModel;	// 計算用マトリックス
		D3DXMATRIX	mtxParent;					// 親のマトリックス

		// パーツのワールドマトリックスを初期化
		D3DXMatrixIdentity(&g_AutoPlayer.aModel[nCntModel].mtxWorld);

		// パーツの向きを反映
		D3DXMatrixRotationYawPitchRoll(&mtxRotModel, g_AutoPlayer.aModel[nCntModel].rot.y, g_AutoPlayer.aModel[nCntModel].rot.x, g_AutoPlayer.aModel[nCntModel].rot.z);
		D3DXMatrixMultiply(&g_AutoPlayer.aModel[nCntModel].mtxWorld, &g_AutoPlayer.aModel[nCntModel].mtxWorld, &mtxRotModel);

		// パーツの位置を反映
		D3DXMatrixTranslation(&mtxTransModel, g_AutoPlayer.aModel[nCntModel].pos.x, g_AutoPlayer.aModel[nCntModel].pos.y, g_AutoPlayer.aModel[nCntModel].pos.z);
		D3DXMatrixMultiply(&g_AutoPlayer.aModel[nCntModel].mtxWorld, &g_AutoPlayer.aModel[nCntModel].mtxWorld, &mtxTransModel);

		// パーツの親マトリックスを設定
		if (g_AutoPlayer.aModel[nCntModel].nIdxModelParent != -1)
		{ // 親モデルがある場合
			mtxParent = g_AutoPlayer.aModel[g_AutoPlayer.aModel[nCntModel].nIdxModelParent].mtxWorld;
		}
		else
		{ // 親モデルがない場合
			mtxParent = g_AutoPlayer.mtxWorld;	// プレイヤーのマトリックスを設定
		}

		// 算出したパーツのワールドマトリックスと親モデルのマトリックスを掛け合わせる
		D3DXMatrixMultiply(&g_AutoPlayer.aModel[nCntModel].mtxWorld, &g_AutoPlayer.aModel[nCntModel].mtxWorld, &mtxParent);

		// パーツのワールドマトリックスを設定
		pDevice->SetTransform(D3DTS_WORLD, &g_AutoPlayer.aModel[nCntModel].mtxWorld);

		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_AutoPlayer.aModel[nCntModel].pBuffMat->GetBufferPointer();

		// マテリアルごとにプレイヤーを描画
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_AutoPlayer.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			// マテリアルの設定
			pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

			// テクスチャの設定
			pDevice->SetTexture(0, g_AutoPlayer.aModel[nCntModel].apTexture[nCntMat]);

			// プレイヤーパーツの描画
			g_AutoPlayer.aModel[nCntModel].pMesh->DrawSubset(nCntMat);
		}

	}
	// 保存していたマテリアルに戻す
	pDevice->SetMaterial(&matDef);
}

//======================================================================================
// オートプレイヤーの情報を渡す
//======================================================================================
AutoPlayer* GetAutoPlayer(void)
{
	return &g_AutoPlayer;
}

//======================================================================================
// モーションの初期化処理
//======================================================================================
void InitAutoMotion(void)
{
	// MOVE[1]
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].aKeyInfo[0] = g_aKeyNeutral[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].aKeyInfo[1] = g_aKeyNeutral[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].bLoop = true;	// ループあり
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].nNumKey = 2;	// キーの総数

	// TITLE[1]
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[0] = g_aKeyTitle[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[1] = g_aKeyTitle[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[2] = g_aKeyTitle[2];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[3] = g_aKeyTitle[3];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[4] = g_aKeyNeutral[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[5] = g_aKeyNeutral[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[6] = g_aKeyNeutral[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[7] = g_aKeyNeutral[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].bLoop = true;	// ループあり
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_MOVE].nNumKey = 8;	// キーの総数

	// GAMECLEAR[2]
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[0] = g_aKeyClear[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[1] = g_aKeyClear[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[2] = g_aKeyClear[2];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[3] = g_aKeyClear[3];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[4] = g_aKeyClear[4];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[5] = g_aKeyClear[5];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[6] = g_aKeyClear[6];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[7] = g_aKeyClear[7];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[8] = g_aKeyClear[8];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[9] = g_aKeyClear[9];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[10] = g_aKeyClear[10];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].bLoop = true;	// ループあり
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_ACTION].nNumKey = 11;	// キーの総数

	// GAMEOVER[3]
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[0] = g_aKeyOver[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[1] = g_aKeyOver[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[2] = g_aKeyOver[2];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[3] = g_aKeyOver[3];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_JUMP].bLoop = true;	// ループあり
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_JUMP].nNumKey = 4;	// キーの総数

	// LANDING[4]
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_LANDING].aKeyInfo[0] = g_aKeyResult[0];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_LANDING].aKeyInfo[1] = g_aKeyResult[1];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_LANDING].aKeyInfo[2] = g_aKeyResult[2];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_LANDING].aKeyInfo[3] = g_aKeyResult[3];
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_LANDING].bLoop = true;		// ループあり
	g_AutoPlayer.aMotionInfo[MOTIONTYPE_LANDING].nNumKey = 4;	// キーの総数
}

//======================================================================================
// モーションの更新処理
//======================================================================================
void UpdateAutoMotion(void)
{
	// 全モデル(パーツ)ごとに位置、向きを更新
	// fDiffKeyは現在のキーと次のキーとの差分を取得
	// fRateKeyは現在のキーが何フレーム処理されたかの割合を取得
	for (int nCntModel = RESET_DATA; nCntModel < g_AutoPlayer.nNumModel; nCntModel++)
	{
		KEY Key				= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].aKeyInfo[g_AutoPlayer.nKey].aKey[nCntModel];													// 現在のキー
		KEY KeyNext			= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].aKeyInfo[(g_AutoPlayer.nKey + 1) % g_AutoPlayer.nNumKey].aKey[nCntModel];						// 次のフレームのキー
		KEY KeyBlend		= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].aKeyInfo[g_AutoPlayer.nKeyBlend].aKey[nCntModel];											// ブレンドモーションの現在のキー
		KEY KeyNextBlend	= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].aKeyInfo[(g_AutoPlayer.nKeyBlend + 1) % g_AutoPlayer.nNumKeyBlend].aKey[nCntModel];		// ブレンドモーションの次のキー
		float fRateKey		= (float)g_AutoPlayer.nCounterMotion / (float)g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].aKeyInfo[g_AutoPlayer.nKey].nFrame;					// 現在のモーションカウンター / 現在の再生フレーム
		float fRateKeyBlend = (float)g_AutoPlayer.nCounterMotionBlend / (float)g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].aKeyInfo[g_AutoPlayer.nKeyBlend].nFrame;	// ブレンドモーションカウンター / ブレンドモーションフレーム
		float fRateBlend	= (float)g_AutoPlayer.nCounterBlend / (float)g_AutoPlayer.nFrameBlend;	// ブレンドフレームを処理している比率
		float fDiffKey		= 0.0f;	// 現在のモーションの次のキーと現在のキーの差分
		float fDiffKeyBlend = 0.0f;	// ブレンドモーションの次のキーと現在のキーの差分
		float fDiffBrend	= 0.0f;	// 現在のモーションとブレンドモーションとの差分
		float fPosXCurrent	= 0.0f;	// 現在のX座標の位置を格納
		float fPosYCurrent	= 0.0f;	// 現在のY座標の位置を格納
		float fPosZCurrent	= 0.0f;	// 現在のZ座標の位置を格納
		float fRotXCurrent	= 0.0f;	// 現在のX座標の角度を格納
		float fRotYCurrent	= 0.0f;	// 現在のY座標の角度を格納
		float fRotZCurrent	= 0.0f;	// 現在のZ座標の角度を格納
		float fPosXBlend	= 0.0f;	// ブレンドモーションのX座標の位置を格納
		float fPosYBlend	= 0.0f;	// ブレンドモーションのY座標の位置を格納
		float fPosZBlend	= 0.0f;	// ブレンドモーションのZ座標の位置を格納
		float fRotXBlend	= 0.0f;	// ブレンドモーションのX座標の角度を格納
		float fRotYBlend	= 0.0f;	// ブレンドモーションのY座標の角度を格納
		float fRotZBlend	= 0.0f;	// ブレンドモーションのZ座標の角度を格納
		float fPosX			= 0.0f;	// 求める値[X座標の位置]
		float fPosY			= 0.0f; // 求める値[Y座標の位置]
		float fPosZ			= 0.0f; // 求める値[Z座標の位置]
		float fRotX			= 0.0f; // 求める値[X座標の角度]
		float fRotY			= 0.0f; // 求める値[Y座標の角度]
		float fRotZ			= 0.0f; // 求める値[Z座標の角度]

		if (g_AutoPlayer.bBlendMotion == true)	// ブレンド有の場合
		{
			// 位置の更新 [Integer division by zero]に対処すること
			// X
			// 現在のモーション情報
			fDiffKey = KeyNext.fPosX - Key.fPosX;
			fPosXCurrent = Key.fPosX + (fDiffKey * fRateKey);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fPosX - KeyBlend.fPosX;
			fPosXBlend = KeyBlend.fPosX + (fDiffKeyBlend * fRateKeyBlend);
			// 差分を求め、位置を求める
			fDiffBrend = fPosXBlend - fPosXCurrent;
			fPosX = fPosXCurrent + (fDiffBrend * fRateBlend);
			
			// Y
			// 現在のモーション情報
			fDiffKey = KeyNext.fPosY - Key.fPosY;
			fPosYCurrent = Key.fPosY + (fDiffKey * fRateKey);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fPosY - KeyBlend.fPosY;
			fPosYBlend = KeyBlend.fPosY + (fDiffKeyBlend * fRateKeyBlend);
			// 差分を求め、位置を求める
			fDiffBrend = fPosYBlend - fPosYCurrent;
			fPosY = fPosYCurrent + (fDiffBrend * fRateBlend);

			// Z
			// 現在のモーション情報
			fDiffKey = KeyNext.fPosZ - Key.fPosZ;
			fPosZCurrent = Key.fPosZ + (fDiffKey * fRateKey);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fPosZ - KeyBlend.fPosZ;
			fPosZBlend = KeyBlend.fPosZ + (fDiffKeyBlend * fRateKeyBlend);

			// 差分を求め、位置を求める
			fDiffBrend = fPosZBlend - fPosZCurrent;
			fPosZ = fPosZCurrent + (fDiffBrend * fRateBlend);
			
			// 角度の更新
			// X
			// 現在のモーション情報
			fDiffKey = KeyNext.fRotX - Key.fRotX;
			fRotXCurrent = Key.fRotX + (fDiffKey * fRateKey);
			// 角度補正
			fRotXCurrent = AngleCorrection(fRotXCurrent);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fRotX - KeyBlend.fRotX;
			// 角度補正
			fDiffKeyBlend = AngleCorrection(fDiffKeyBlend);
			fRotXBlend = KeyBlend.fRotX + (fDiffKeyBlend * fRateKeyBlend);
			// 差分を求め、位置を求める
			fDiffBrend = fRotXBlend - fRotXCurrent;
			fRotX = fRotXCurrent + (fDiffBrend * fRateBlend);
			
			// Y
			// 現在のモーション情報
			fDiffKey = KeyNext.fRotY - Key.fRotY;
			fRotYCurrent = Key.fRotY + (fDiffKey * fRateKey);
			// 角度補正
			fRotYCurrent = AngleCorrection(fRotYCurrent);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fRotY - KeyBlend.fRotY;
			// 角度補正
			fDiffKeyBlend = AngleCorrection(fDiffKeyBlend);
			fRotYBlend = KeyBlend.fRotY + (fDiffKeyBlend * fRateKeyBlend);
			// 差分を求め、位置を求める
			fDiffBrend = fRotYBlend - fRotYCurrent;
			fRotY = fRotYCurrent + (fDiffBrend * fRateBlend);

			// Z
			{
				// 現在のモーション情報
				fDiffKey = KeyNext.fRotZ - Key.fRotZ;
				fRotZCurrent = Key.fRotZ + (fDiffKey * fRateKey);
				fRotZCurrent = AngleCorrection(fRotZCurrent);
				// ブレンドモーション情報
				fDiffKeyBlend = KeyNextBlend.fRotZ - KeyBlend.fRotZ;
				// 角度補正
				fDiffKeyBlend = AngleCorrection(fDiffKeyBlend);
				fRotZBlend = KeyBlend.fRotZ + (fDiffKeyBlend * fRateKeyBlend);
				// 差分を求め、位置を求める
				fDiffBrend = fRotZBlend - fRotZCurrent;
				fRotZ = fRotZCurrent + (fDiffBrend * fRateBlend);
			}
		}
		else // ブレンド無の場合
		{
			// 位置の更新 [Integer division by zero]に対処すること
			// X
			fDiffKey = KeyNext.fPosX - Key.fPosX;
			fPosX = Key.fPosX + fDiffKey * fRateKey;

			// Y
			fDiffKey = KeyNext.fPosY - Key.fPosY;
			fPosY = Key.fPosY + fDiffKey * fRateKey;

			// Z
			fDiffKey = KeyNext.fPosZ - Key.fPosZ;
			fPosZ = Key.fPosZ + fDiffKey * fRateKey;

			// 角度の更新
			// X
			fDiffKey = KeyNext.fRotX - Key.fRotX;
			// 角度補正
			fDiffKey = AngleCorrection(fDiffKey);
			fRotX = Key.fRotX + fDiffKey * fRateKey;

			// Y
			fDiffKey = KeyNext.fRotY - Key.fRotY;
			// 角度補正
			fDiffKey = AngleCorrection(fDiffKey);
			fRotY = Key.fRotY + fDiffKey * fRateKey;

			// Z
			fDiffKey = KeyNext.fRotZ - Key.fRotZ;
			fDiffKey = AngleCorrection(fDiffKey);
			fRotZ = Key.fRotZ + fDiffKey * fRateKey;
		}

		// 角度補正
		fRotX = AngleCorrection(fRotX);
		fRotY = AngleCorrection(fRotY);
		fRotZ = AngleCorrection(fRotZ);

		// モデルの位置を更新
		g_AutoPlayer.aModel[nCntModel].pos.x = fPosX + g_AutoPlayer.aOffSet[nCntModel].x;
		g_AutoPlayer.aModel[nCntModel].pos.y = fPosY + g_AutoPlayer.aOffSet[nCntModel].y;
		g_AutoPlayer.aModel[nCntModel].pos.z = fPosZ + g_AutoPlayer.aOffSet[nCntModel].z;

		// モデルの角度を更新
		g_AutoPlayer.aModel[nCntModel].rot.x = fRotX + g_AutoPlayer.aOffSetRot[nCntModel].x;
		g_AutoPlayer.aModel[nCntModel].rot.y = fRotY + g_AutoPlayer.aOffSetRot[nCntModel].y;
		g_AutoPlayer.aModel[nCntModel].rot.z = fRotZ + g_AutoPlayer.aOffSetRot[nCntModel].z;

		// 角度補正
		g_AutoPlayer.aModel[nCntModel].rot.x = AngleCorrection(g_AutoPlayer.aModel[nCntModel].rot.x);
		g_AutoPlayer.aModel[nCntModel].rot.y = AngleCorrection(g_AutoPlayer.aModel[nCntModel].rot.y);
		g_AutoPlayer.aModel[nCntModel].rot.z = AngleCorrection(g_AutoPlayer.aModel[nCntModel].rot.z);
	}

	if (g_AutoPlayer.bBlendMotion == true)
	{
		g_AutoPlayer.nCounterMotionBlend++;	// ブレンドモーションカウンターを加算[裏で稼働しているモーション]
		if (g_AutoPlayer.nCounterMotionBlend >= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].aKeyInfo[g_AutoPlayer.nKeyBlend].nFrame)
		{
			g_AutoPlayer.nKeyBlend++;
			g_AutoPlayer.nCounterMotionBlend = RESET_DATA;
			g_AutoPlayer.nKeyBlend = g_AutoPlayer.nKeyBlend % g_AutoPlayer.nNumKeyBlend;
		}

		g_AutoPlayer.nCounterBlend++;	// ブレンドカウンターを加算
		if (g_AutoPlayer.nCounterBlend >= g_AutoPlayer.nFrameBlend)
		{
			g_AutoPlayer.bBlendMotion = false;
			g_AutoPlayer.bFinishMotion = false;
			g_AutoPlayer.nCounterBlend = RESET_DATA;
			g_AutoPlayer.motionType = g_AutoPlayer.motionTypeBlend;
			g_AutoPlayer.bLoopMotion = g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].bLoop;
			g_AutoPlayer.nNumKey = (int)g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].nNumKey;
			g_AutoPlayer.nKey = g_AutoPlayer.nKeyBlend;
			g_AutoPlayer.nCounterMotion = g_AutoPlayer.nCounterMotionBlend;
		}
	}
	else
	{	// ブレンド無
		g_AutoPlayer.nCounterMotion++;
		if (g_AutoPlayer.nCounterMotion >= g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].aKeyInfo[g_AutoPlayer.nKey].nFrame)
		{
			g_AutoPlayer.nCounterMotion = RESET_DATA;
			g_AutoPlayer.nKey++;
			g_AutoPlayer.nKey = g_AutoPlayer.nKey % g_AutoPlayer.nNumKey;
		}
	}
	PrintDebugProc("%d", g_AutoPlayer.nKey);
}

//======================================================================================
// モーションの設定
//======================================================================================
void SetAutoMotion(MOTIONTYPE type, bool bBlendMotion, int nFrameBlend)
{
	g_AutoPlayer.bBlendMotion = bBlendMotion;	// ブレンド状態を設定
	if (g_AutoPlayer.bBlendMotion == true)
	{ // ブレンドモーションの場合
		g_AutoPlayer.motionTypeBlend = type;
		g_AutoPlayer.nFrameBlend = nFrameBlend;
		g_AutoPlayer.nNumKeyBlend = g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].nNumKey;
		g_AutoPlayer.nKeyBlend = 0;

		g_AutoPlayer.bLoopMotionBlend = g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionTypeBlend].bLoop;
		g_AutoPlayer.nCounterMotionBlend = RESET_DATA;
		g_AutoPlayer.nCounterBlend = RESET_DATA;
	}
	else
	{ // 通常の場合
		g_AutoPlayer.motionType = type;
		g_AutoPlayer.nNumKey = g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].nNumKey;
		g_AutoPlayer.nKey = 0;
		g_AutoPlayer.nCounterMotion = RESET_DATA;
		g_AutoPlayer.bLoopMotion = g_AutoPlayer.aMotionInfo[g_AutoPlayer.motionType].bLoop;

		// プレイヤーのオフセット情報を設定
		SetAutoPlayerOffset();
	}
}

//======================================================================================
// オートプレイヤーのオフセット情報を設定
//======================================================================================
void SetAutoPlayerOffset(void)
{
	// 頭[0]の情報を設定
	g_AutoPlayer.aModel[0].nIdxModelParent = -1;
	g_AutoPlayer.aModel[0].pos = D3DXVECTOR3(0.0f, 19.5f, 0.0f);
	g_AutoPlayer.aOffSet[0] = g_AutoPlayer.aModel[0].pos;
	g_AutoPlayer.aModel[0].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_AutoPlayer.aOffSetRot[0] = g_AutoPlayer.aModel[0].rot;
	// 左腕[1]の情報を設定
	g_AutoPlayer.aModel[1].nIdxModelParent = 0;
	g_AutoPlayer.aModel[1].pos = D3DXVECTOR3(12.5f, -2.0f, 0.0f);
	g_AutoPlayer.aOffSet[1] = g_AutoPlayer.aModel[1].pos;
	g_AutoPlayer.aModel[1].rot = D3DXVECTOR3(0.0f, 0.0f, 4.75f);
	g_AutoPlayer.aOffSetRot[1] = g_AutoPlayer.aModel[1].rot;
	// 右腕[2]の情報を設定
	g_AutoPlayer.aModel[2].nIdxModelParent = 0;
	g_AutoPlayer.aModel[2].pos = D3DXVECTOR3(-12.5f, -2.0f, 0.0f);
	g_AutoPlayer.aOffSet[2] = g_AutoPlayer.aModel[2].pos;
	g_AutoPlayer.aModel[2].rot = D3DXVECTOR3(0.0f, 0.0f, -4.75f);
	g_AutoPlayer.aOffSetRot[2] = g_AutoPlayer.aModel[2].rot;
	// 左足[3]の情報を設定
	g_AutoPlayer.aModel[3].nIdxModelParent = 0;
	g_AutoPlayer.aModel[3].pos = D3DXVECTOR3(5.0f, -12.5f, 0.0f);
	g_AutoPlayer.aOffSet[3] = g_AutoPlayer.aModel[3].pos;
	g_AutoPlayer.aModel[3].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_AutoPlayer.aOffSetRot[3] = g_AutoPlayer.aModel[3].rot;
	// 右足[4]の情報を設定
	g_AutoPlayer.aModel[4].nIdxModelParent = 0;
	g_AutoPlayer.aModel[4].pos = D3DXVECTOR3(-5.0f, -12.5f, 0.0f);
	g_AutoPlayer.aOffSet[4] = g_AutoPlayer.aModel[4].pos;
	g_AutoPlayer.aModel[4].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_AutoPlayer.aOffSetRot[4] = g_AutoPlayer.aModel[4].rot;
}
