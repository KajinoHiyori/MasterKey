//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[big_player.cpp]
//
//======================================================================================
#include "main.h"
#include "big_player.h"
#include "player.h"
#include "goal.h"
#include "debugproc.h"
#include "model.h"
#include "shadow.h"
#include "meshring.h"
#include "meshfield.h"
#include "block.h"
#include "decoration.h"
#include "penwall.h"
#include "key.h"
#include "coin.h"
#include "effect.h"
#include "particle.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "sound.h"
#include "calculation.h"

// マクロ定義
#define MOVE			(g_bigPlayer.fMove)				// 移動量
#define MOVE_NORMAL		(1.5f)							// 通常時の移動量
#define MOVE_CLEAR		(1.5f)							// クリア時の移動量
#define STICK_MOVE		(0.04688f)					// ステックの入力値を用いた際の移動量[通常]
#define JUMP			(17.0f)							// ジャンプ
#define ROTATE			(0.05f)							// 回転量
#define SHADOW			(10.0f)							// 影の大きさ
#define COLLISION		(10.0f)							// 当たり判定
#define COLLISION_W		(10.5f)							// 当たり判定(幅)
#define COLLISION_H		(37.5f)							// 当たり判定(高度)
#define MOVE_NEUTRAL	(10)							// 移動と待機のモーションブレンド
#define INERTIA			(g_bigPlayer.fInertia)				// 慣性
#define INERTIA_NORMAL	(0.9f)							// 通常時の慣性
#define INERTIA_CLEAR	(0.1f)							// クリア時の慣性
#define INERTIA_JUMP	(0.1f)							// 慣性(ジャンプ)
#define CORRECTION_ROT	(0.1f)							// 回転の減衰係数
#define NEUTRAL_MOTION	(0.5f)							// 待機モーションへの遷移
#define RIGHT			(D3DX_PI / 2)					// 右を向く
#define LEFT			(-(D3DX_PI / 2))				// 左を向く
#define BACK			(D3DX_PI)						// 後ろを向く
#define FRONT			(0.0f)							// 正面を向く
#define RIGHT_BACK		(D3DX_PI / 4 + D3DX_PI / 2)		// 右後ろ
#define RIGHT_FRONT		(D3DX_PI / 4)					// 右手前
#define LEFT_BACK		(-(D3DX_PI / 4 + D3DX_PI / 2))	// 左後ろ
#define LEFT_FRONT		(-(D3DX_PI / 4))				// 左手前
#define LENGTH			(191.0f)						// フィールドの範囲
#define LIFE			(20)							// エフェクトの寿命
#define GRAVITY			(0.75f)							// 重力
#define LAND_VIBLATION	(30000)							// 着地のバイブレーション
#define POS				(D3DXVECTOR3(0.0f, 50.0f, 0.0f))				// プレイヤーの位置
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN			(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// プレイヤーの大きさの初期化値(最小)
#define VTX_MAX			(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// プレイヤーの大きさの初期化値(最大)

// グローバル変数
BigPlayer g_bigPlayer;	// プレイヤーの情報を格納
int g_nCounterDisp;		// 表示状態を管理

// モデルの読み込み
const char* c_apFilenameBigModel[MAX_MODEL] =
{
	"data\\MODEL\\bigplayer\\00_bigbody.x",		// 胴体[0]
	"data\\MODEL\\bigplayer\\01_bigLarm.x",		// 左腕[1]
	"data\\MODEL\\bigplayer\\02_bigRarm.x",		// 右腕[2]
	"data\\MODEL\\bigplayer\\03_bigLfoot.x",	// 左足[3]
	"data\\MODEL\\bigplayer\\04_bigRfoot.x",	// 右足[4]
};

// キー情報
static KEY_INFO g_aKeyNeutral[]	// NEUTORAL[0]
{
	// KEY0
	{40,	// 再生フレーム
	{{0.00f,  0.60f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.69f,  0.00f, -0.79f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.69f,  0.00f,  0.79f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY1
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f, -0.79f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f,  0.79f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}}	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyMove[]	// MOVE[1]
{
	// KEY0
	{5,	// 再生フレーム
	{{0.00f,  0.60f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.85f, -0.00f, -1.19f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.91f, -0.00f,  1.19f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.53f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.31f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY1
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 1.51f, -0.00f, -1.19f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.48f, -0.00f,  1.19f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-1.04f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ4

	// KEY2
	{5,	// 再生フレーム
	{{0.00f,  0.60f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.91f, -0.00f, -1.19f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.85f, -0.00f,  1.19f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.31f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.53f,  0.00f,  0.00f}}},	// パーツ4

	// KEY3
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-1.48f, -0.00f, -1.19f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 1.51f, -0.00f,  1.19f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-1.04f,  0.00f,  0.00f}}},	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyAction[]	// ACTION[2]
{
	// KEY0
	{20,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.41f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.54f, -0.41f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.54f,  0.41f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.41f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.41f,  0.00f,  0.00f}}},	// パーツ4

	// KEY1
	{20,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.22f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.54f,  0.31f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.54f,  -0.31f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.22f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.22f,  0.00f,  0.00f}}},	// パーツ4

	// KEY2
	{20,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.19f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  1.54f,  1.88f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f, -1.54f, -1.88f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.16f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.50f,  0.00f,  0.00f}}},	// パーツ4

	// KEY3
	{20,	// 再生フレーム
	{{0.00f,  5.90f,  0.00f,	 0.19f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.35f,  0.66f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.35f, -0.66f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.97f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.91f,  0.00f,  0.00f}}},	// パーツ4

	// KEY4
	{20,	// 再生フレーム
	{{0.00f,  2.40f,  0.00f,	 0.19f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.35f,  0.66f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.35f, -0.66f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.19f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.28f,  0.00f,  0.00f}}},	// パーツ4

	// KEY5
	{20,	// 再生フレーム
	{{0.00f,  0.60f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.69f,  0.00f, -0.79f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.69f,  0.00f,  0.79f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.13f,  0.00f,  0.00f}}},	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyJump[]	// JUMP[3]
{
	// KEY0
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.22f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  1.01f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f, -1.01f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.25f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.31f,  0.00f,  0.00f}}},	// パーツ4

	// KEY1
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.38f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f, -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.47f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.53f,  0.00f,  0.00f}}},	// パーツ4

	// KEY2
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.47f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.72f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.75f,  0.00f,  -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.94f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.94f,  0.00f,  0.00f}}},	// パーツ4

	// KEY3
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.47f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-0.72f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-0.75f,  0.00f, -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.94f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.94f,  0.00f,  0.00f}}},	// パーツ4

	// KEY4
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.25f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-1.29f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.00f,  0.00f, -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	-0.47f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	-0.50f,  0.00f,  0.00f}}},	// パーツ4

	  // KEY4
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.19f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-2.04f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.85f,  0.00f,  -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.54f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.66f,  0.00f,  0.00f}}},	// パーツ4
};

// キー情報
static KEY_INFO g_aKeyLanding[]	// LANDING[4]
{
	// KEY0
	{5,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	-0.06f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	-1.51f,  0.00f,  1.29f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	-1.41f,  0.00f, -1.38f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.10f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.13f,  0.00f,  0.00f}}},	// パーツ4

	 // KEY1
	{15,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f, -0.79f},	// パーツ1
	 {0.00f,  0.00f,  0.00f,	 0.69f,  0.00f,  0.79f},	// パーツ2
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ3
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ4
};

//======================================================================================
// 巨大化後のプレイヤーの初期化処理
//======================================================================================
void InitBigPlayer(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ

	// モーションの初期化処理
	InitBigMotion();

	// 初期化
	g_bigPlayer.pos						= POS;					// 位置
	g_bigPlayer.posOld					= DEFAULT;				// 前回の位置
	g_bigPlayer.move					= DEFAULT;				// 移動量
	g_bigPlayer.rot						= DEFAULT;				// 向き
	g_bigPlayer.rotDest					= DEFAULT;				// 目的の向き
	g_bigPlayer.nIdxShadow				= -1;					// 影のインデックス(NULL)
	g_bigPlayer.state					= BIGPLAYERSTATE_NONE;	// プレイヤーの状態を管理
	g_bigPlayer.nCounterState			= RESET_DATA;			// 状態管理カウンターの初期化
	g_bigPlayer.bJump					= false;				// ジャンプ状態の管理
	g_bigPlayer.bMove					= false;				// 移動状態を管理
	g_bigPlayer.bMoveOld				= false;				// 過去の移動状態を管理
	g_bigPlayer.bRedKey					= false;				// RedKeyの取得状態を管理[trueで取得済み]
	g_bigPlayer.bGreenKey				= false;				// GreenKeyの取得状態を管理[trueで取得済み]
	g_bigPlayer.bCyanKey				= false;				// CyanKeyの取得状態を管理[trueで取得済み]
	g_bigPlayer.bDisp					= false;				// 表示状態
	g_bigPlayer.fMove					= MOVE_CLEAR;			// 通常時の移動量
	g_bigPlayer.fInertia				= INERTIA_CLEAR;		// 通常時の慣性
	g_bigPlayer.nNumMotion				= MOTIONTYPE_MAX;											// モーションの総数を設定
	g_bigPlayer.motionType				= MOTIONTYPE_NEUTRAL;										// 現在のモーション(待機)
	g_bigPlayer.bLoopMotion				= g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].bLoop;	// モーションのループを管理
	g_bigPlayer.nNumKey					= g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].nNumKey;	// キーの総数
	g_bigPlayer.nKey					= RESET_DATA;			// 現在実行されているキー
	g_bigPlayer.nCounterMotion			= RESET_DATA;			// キーモーションカウンター
	g_bigPlayer.nNumModel				= MAX_MODEL;			// モデル数
	g_bigPlayer.bFinishMotion			= false;				// モーションが終了していない
	g_bigPlayer.bBlendMotion			= false;				// ブレンドモーションを行わない
	g_bigPlayer.motionTypeBlend			= MOTIONTYPE_NEUTRAL;	// ブレンドモーションの種類
	g_bigPlayer.bLoopMotionBlend		= g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].bLoop;		// ブレンドモーションのループを管理
	g_bigPlayer.nNumKeyBlend			= g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].nNumKey;	// ブレンドモーションのキー総数
	g_bigPlayer.nKeyBlend				= RESET_DATA;	// ブレンドモーションの実行されているキー
	g_bigPlayer.nCounterMotionBlend		= RESET_DATA;	// ブレンドモーションキーカウンター
	g_bigPlayer.nFrameBlend				= RESET_DATA;	// 何フレームかけてブレンドモーションを行うか
	g_bigPlayer.nCounterBlend			= RESET_DATA;	// ブレンドカウンター

	g_nCounterDisp = RESET_DATA;	// 表示切替回数をカウント

	for (int nCntModel = RESET_DATA; nCntModel < MAX_MODEL; nCntModel++)
	{
		// Xファイルの読み込み
		D3DXLoadMeshFromX(c_apFilenameBigModel[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_bigPlayer.aModel[nCntModel].pBuffMat, NULL, &g_bigPlayer.aModel[nCntModel].dwNumMat, &g_bigPlayer.aModel[nCntModel].pMesh);
	
		// 頂点数を取得
		nNumVtx = g_bigPlayer.aModel[nCntModel].pMesh->GetNumVertices();
		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_bigPlayer.aModel[nCntModel].pMesh->GetFVF());
	
		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_bigPlayer.aModel[nCntModel].pBuffMat->GetBufferPointer();

		for (int nCntMat = RESET_DATA; nCntMat < (int)g_bigPlayer.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				// テクスチャの読み込み
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_bigPlayer.aModel[nCntModel].apTexture[nCntMat]);
			}
		}
	
	}

	// 巨大化後のプレイヤーのオフセット情報を設定
	SetBigPlayerOffset();
}

//======================================================================================
// 巨大化後のプレイヤーの終了処理
//======================================================================================
void UninitBigPlayer(void)
{
	for (int nCntModel = RESET_DATA; nCntModel < g_bigPlayer.nNumModel; nCntModel++)
	{
		// メッシュの破棄
		if (g_bigPlayer.aModel[nCntModel].pMesh != NULL)
		{
			g_bigPlayer.aModel[nCntModel].pMesh->Release();
			g_bigPlayer.aModel[nCntModel].pMesh = NULL;
		}

		// テクスチャの破棄
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_bigPlayer.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_bigPlayer.aModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_bigPlayer.aModel[nCntModel].apTexture[nCntMat]->Release();
				g_bigPlayer.aModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}

		// マテリアルの破棄
		if (g_bigPlayer.aModel[nCntModel].pBuffMat != NULL)
		{
			g_bigPlayer.aModel[nCntModel].pBuffMat->Release();
			g_bigPlayer.aModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// 巨大化後のレイヤーの更新処理
//======================================================================================
void UpdateBigPlayer(void)
{
	Camera *pCamera = GetCamera();
	Goal* pGoal = GetGoal();
	// スティックの角度を取得
	XINPUT_STATE xInputState = GetJoypadState();
	float fRotDiffKey = 0.0f;	// キー入力時の角度補正計算用
	float fRotDiffPad = 0.0f;	// ジョイパッド入力時の角度補正計算用
	float fAngle = 0.0f;	// 角度
	int nValueH = 0;		// 水平方向の入力を保存
	int nValueV = 0;		// 垂直方向の入力を保存
	float fMove = 0.0f;		// 移動量を指定

	// 出現時の点滅を管理
	if (g_bigPlayer.state == PLAYERSTATE_GOAL)	
	{
		g_bigPlayer.nCounterState--;
		if (g_bigPlayer.nCounterState <= RESET_DATA)
		{
			g_bigPlayer.bDisp = g_bigPlayer.bDisp ^ XOR_ONE;
			g_bigPlayer.nCounterState = 20;
			g_nCounterDisp++;
		}
		if (g_nCounterDisp >= 5)
		{
			g_bigPlayer.state = BIGPLAYERSTATE_RUSH;
		}
	}

	if (g_bigPlayer.bDisp == true)
	{
		// 過去の情報を保存
		g_bigPlayer.posOld = g_bigPlayer.pos;
		g_bigPlayer.bMoveOld = g_bigPlayer.bMove;

		if (pGoal->state == GOALSTATE_END)	// ゴール後は移動量か慣性を変化させる
		{
			g_bigPlayer.fMove = MOVE_CLEAR;
			g_bigPlayer.fInertia = INERTIA_CLEAR;
		}

		// 移動/ジャンプの処理
		if (g_bigPlayer.motionType != MOTIONTYPE_LANDING && g_bigPlayer.motionType != MOTIONTYPE_ACTION && g_bigPlayer.state == BIGPLAYERSTATE_RUSH)
		{
			// キーボード/ジョイパッド[十字キー]移動操作
			if ((GetKeyboardPress(DIK_A) == true || GetKeyboardPress(DIK_D) == true || GetKeyboardPress(DIK_W) == true || GetKeyboardPress(DIK_S) == true) || // WASD移動
				(GetJoypadPress(JOYKEY_LEFT) == true || GetJoypadPress(JOYKEY_RIGHT) == true || GetJoypadPress(JOYKEY_UP) == true || GetJoypadPress(JOYKEY_DOWN) == true))	// 十字キー移動
			{
				// 移動情報をリセット
				g_bigPlayer.bMove = true;
				if (pGoal->state == GOALSTATE_END)
				{
					SetParticle(PARTICLETYPE_RUSH, g_bigPlayer.pos, COLOR_WHITE, 10);
					SetEffect(g_bigPlayer.pos, DEFAULT, COLOR_ORANGE, EFFECTTYPE_EXPLOSION, 0.0f, 20, 10.0f);
				}

				// 移動を管理
				if (GetKeyboardPress(DIK_A) == true || GetJoypadPress(JOYKEY_LEFT) == true)	// 右に移動
				{
					if (GetKeyboardPress(DIK_W) == true || GetJoypadPress(JOYKEY_UP) == true)	// 奥に移動
					{
						g_bigPlayer.move.x += sinf(pCamera->rot.y - D3DX_PI / 4) * MOVE;
						g_bigPlayer.move.z += cosf(pCamera->rot.y - D3DX_PI / 4) * MOVE;
					}
					else if (GetKeyboardPress(DIK_S) == true || GetJoypadPress(JOYKEY_DOWN) == true)	// 手前に移動
					{
						g_bigPlayer.move.x -= sinf(pCamera->rot.y + D3DX_PI / 4) * MOVE;
						g_bigPlayer.move.z -= cosf(pCamera->rot.y + D3DX_PI / 4) * MOVE;
					}
					else
					{
						g_bigPlayer.move.x -= cosf(pCamera->rot.y) * MOVE;
						g_bigPlayer.move.z += sinf(pCamera->rot.y) * MOVE;
					}
				}
				else if (GetKeyboardPress(DIK_D) == true || GetJoypadPress(JOYKEY_RIGHT) == true)	// 左に移動
				{
					if (GetKeyboardPress(DIK_W) == true || GetJoypadPress(JOYKEY_UP) == true)	// 奥に移動
					{
						g_bigPlayer.move.x += cosf(pCamera->rot.y - D3DX_PI / 4) * MOVE;
						g_bigPlayer.move.z -= sinf(pCamera->rot.y - D3DX_PI / 4) * MOVE;
					}
					else if (GetKeyboardPress(DIK_S) == true || GetJoypadPress(JOYKEY_DOWN) == true)	// 手前に移動
					{
						g_bigPlayer.move.x += cosf(pCamera->rot.y + D3DX_PI / 4) * MOVE;
						g_bigPlayer.move.z -= sinf(pCamera->rot.y + D3DX_PI / 4) * MOVE;
					}
					else
					{
						g_bigPlayer.move.x += cosf(pCamera->rot.y) * MOVE;
						g_bigPlayer.move.z -= sinf(pCamera->rot.y) * MOVE;
					}
				}
				else if (GetKeyboardPress(DIK_W) == true || GetJoypadPress(JOYKEY_UP) == true)	// 奥に移動
				{
					g_bigPlayer.move.x += sinf(pCamera->rot.y) * MOVE;
					g_bigPlayer.move.z += cosf(pCamera->rot.y) * MOVE;
				}
				else if (GetKeyboardPress(DIK_S) == true || GetJoypadPress(JOYKEY_DOWN) == true)	// 手前に移動
				{
					g_bigPlayer.move.x -= sinf(pCamera->rot.y) * MOVE;
					g_bigPlayer.move.z -= cosf(pCamera->rot.y) * MOVE;
				}

				// プレイヤーの方向を設定
				if (GetKeyboardPress(DIK_A) == true || GetJoypadPress(JOYKEY_LEFT) == true)	// 右に移動
				{
					if (GetKeyboardPress(DIK_W) == true || GetJoypadPress(JOYKEY_UP) == true)	// 奥に移動
					{
						g_bigPlayer.rotDest.y = pCamera->rot.y + D3DX_PI / 2 + D3DX_PI / 4;
					}
					else if (GetKeyboardPress(DIK_S) == true || GetJoypadPress(JOYKEY_DOWN) == true)	// 手前に移動
					{
						g_bigPlayer.rotDest.y = pCamera->rot.y + D3DX_PI / 2 - D3DX_PI / 4;
					}
					else
					{
						g_bigPlayer.rotDest.y = pCamera->rot.y + D3DX_PI / 2;
					}
				}
				else if (GetKeyboardPress(DIK_D) == true || GetJoypadPress(JOYKEY_RIGHT) == true)	// 左に移動
				{
					if (GetKeyboardPress(DIK_W) == true || GetJoypadPress(JOYKEY_UP) == true)	// 奥に移動
					{
						g_bigPlayer.rotDest.y = pCamera->rot.y - D3DX_PI / 2 - D3DX_PI / 4;
					}
					else if (GetKeyboardPress(DIK_S) == true || GetJoypadPress(JOYKEY_DOWN) == true)	// 手前に移動
					{
						g_bigPlayer.rotDest.y = pCamera->rot.y - D3DX_PI / 2 + D3DX_PI / 4;
					}
					else
					{
						g_bigPlayer.rotDest.y = pCamera->rot.y - D3DX_PI / 2;
					}
				}
				else if (GetKeyboardPress(DIK_W) == true || GetJoypadPress(JOYKEY_UP) == true)	// 奥に移動
				{
					g_bigPlayer.rotDest.y = pCamera->rot.y + D3DX_PI;
				}
				else if (GetKeyboardPress(DIK_S) == true || GetJoypadPress(JOYKEY_DOWN) == true)	// 手前に移動
				{
					g_bigPlayer.rotDest.y = pCamera->rot.y;
				}
			}

			// ジョイパッド[アナログスティック]移動操作(stickを倒した値の反映無し)
#if 0
			else if (GetJoypadLeftStick(JOYKEY_LSTICK_LEFT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_RIGHT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_UP) == true || GetJoypadLeftStick(JOYKEY_LSTICK_DOWN) == true)		// 前後左右
			{
				// 移動情報をリセット
				g_bigPlayer.bMove = true;

				// 角度を設定
				fAngle = atan2f(-(float)(xInputState.Gamepad.sThumbLX), (float)(xInputState.Gamepad.sThumbLY));

				if (GetJoypadLeftStick(JOYKEY_LSTICK_LEFT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_RIGHT) == true || GetJoypadLeftStick(JOYKEY_LSTICK_UP) == true || GetJoypadLeftStick(JOYKEY_LSTICK_DOWN) == true)
				{
					g_bigPlayer.move.x += sinf(pCamera->rot.y - fAngle) * MOVE;
					g_bigPlayer.move.z += cosf(pCamera->rot.y - fAngle) * MOVE;
				}
				// プレイヤーの方向を設定
				g_bigPlayer.rotDest.y = +atan2f(-(float)(sinf(pCamera->rot.y - atan2f(-(float)(xInputState.Gamepad.sThumbLX), (float)(xInputState.Gamepad.sThumbLY)))), -(float)cosf(pCamera->rot.y - atan2f(-(float)(xInputState.Gamepad.sThumbLX), (float)(xInputState.Gamepad.sThumbLY))));
			}
#endif	
			// ジョイパッド[アナログスティック]移動操作(stickを倒した値の反映有り)
			else if (GetJoypadLeftStickValue(&nValueH, &nValueV) == true)
			{
				// 移動情報をリセット
				g_bigPlayer.bMove = true;
				if (pGoal->state == GOALSTATE_END)
				{
					SetParticle(PARTICLETYPE_RUSH, g_bigPlayer.pos, COLOR_WHITE, 10);
					SetEffect(g_bigPlayer.pos, DEFAULT, COLOR_ORANGE, EFFECTTYPE_EXPLOSION, 0.0f, 20, 10.0f);
				}
				
				// ステックの値を小さくする[オーバーフロー対策]
				nValueH = nValueH / 1000;
				nValueV = nValueV / 1000;

				fMove = sqrtf((float)(nValueH * nValueH + nValueV * nValueV)) * STICK_MOVE;
				
				fAngle = atan2f(-(float)(nValueH), (float)(nValueV));

				g_bigPlayer.move.x += sinf(pCamera->rot.y - fAngle) * fMove;
				g_bigPlayer.move.z += cosf(pCamera->rot.y - fAngle) * fMove;

				// プレイヤーの方向を設定
				g_bigPlayer.rotDest.y = atan2f(-(float)(sinf(pCamera->rot.y - fAngle)), -(float)cosf(pCamera->rot.y - fAngle));
			}

			// ジャンプ処理
			if ((GetKeyboardTrigger(DIK_SPACE) == true || GetJoypadTrigger(JOYKEY_A) == true) && g_bigPlayer.bJump == false)
			{
				PlaySound(SE_JUMP);
				g_bigPlayer.move.y = JUMP;
				g_bigPlayer.bJump = true;
				SetBigMotion(MOTIONTYPE_JUMP, true, 30);
			}

			// 一定以上の移動量を下回ると移動フラグが折れる
			if (g_bigPlayer.move.x <= NEUTRAL_MOTION && g_bigPlayer.move.x >= -NEUTRAL_MOTION &&
				g_bigPlayer.move.z <= NEUTRAL_MOTION && g_bigPlayer.move.z >= -NEUTRAL_MOTION)
			{
				g_bigPlayer.bMove = false;
			}

			// モーション切り替え
			if (g_bigPlayer.motionType == MOTIONTYPE_JUMP || g_bigPlayer.motionType == MOTIONTYPE_LANDING || g_bigPlayer.motionType == MOTIONTYPE_ACTION)
			{

			}
			else
			{
				if (g_bigPlayer.bMoveOld == false && g_bigPlayer.bMove == true && g_bigPlayer.bJump == false)	// 前回移動しておらず、今回は移動している場合
				{
					SetBigMotion(MOTIONTYPE_MOVE, true, MOVE_NEUTRAL);
				}
				else if (g_bigPlayer.bMoveOld == true && g_bigPlayer.bMove == false && g_bigPlayer.bJump == false)	// 前回移動しており、今回は移動していない場合
				{
					SetBigMotion(MOTIONTYPE_NEUTRAL, true, MOVE_NEUTRAL);
				}
			}
		}

		// モーション切り替え(手動)
#ifdef _DEBUG
		if (GetKeyboardTrigger(DIK_F1) == true)
		{ // 待機
			SetBigMotion(MOTIONTYPE_NEUTRAL, true, MOVE_NEUTRAL);
		}

		if (GetKeyboardTrigger(DIK_F2) == true)
		{ // 移動
			SetBigMotion(MOTIONTYPE_MOVE, true, MOVE_NEUTRAL);
		}

		if (GetKeyboardTrigger(DIK_F3) == true)
		{ // アクション
			SetBigMotion(MOTIONTYPE_ACTION, true, MOVE_NEUTRAL);
		}

		if (GetKeyboardTrigger(DIK_F4) == true)
		{ // ジャンプ
			SetBigMotion(MOTIONTYPE_JUMP, true, MOVE_NEUTRAL);
		}

		if (GetKeyboardTrigger(DIK_F5) == true)
		{ // 着地
			SetBigMotion(MOTIONTYPE_LANDING, true, MOVE_NEUTRAL);
		}
#endif

		// プレイヤーの方向を補正
		fRotDiffKey = g_bigPlayer.rotDest.y - g_bigPlayer.rot.y;	// 差分を計算
		fRotDiffKey = AngleCorrection(fRotDiffKey);					// 角度補正
		g_bigPlayer.rot.y += (fRotDiffKey) * CORRECTION_ROT;		// 変更を反映
		g_bigPlayer.rot.y = AngleCorrection(g_bigPlayer.rot.y);		// 角度補正

		// 重力
		g_bigPlayer.move.y -= GRAVITY;

		// 位置の更新
		g_bigPlayer.pos += g_bigPlayer.move;

		BlockModel* pBlockModel = GetBlockModel();
		MeshField* pMeshField = GetMeshField();
		MODE mode = GetMode();
		float fSize = 430.0f;

		// プレイヤーの行動範囲を制限
		if (pGoal->state != GOALSTATE_END || mode == MODE_TUTORIAL)
		{
			if (g_bigPlayer.pos.x < (pBlockModel[BLOCKTYPE_BOOK000].vtxMin.x + COLLISION))	// 左の壁にぶつかったとき
			{
				g_bigPlayer.pos.x = pBlockModel[BLOCKTYPE_BOOK000].vtxMin.x + COLLISION;
			}
			else if (g_bigPlayer.pos.x > (pBlockModel[BLOCKTYPE_BOOK000].vtxMax.x - COLLISION))	// 右の壁にぶつかったとき
			{
				g_bigPlayer.pos.x = pBlockModel[BLOCKTYPE_BOOK000].vtxMax.x - COLLISION;
			}
			if (g_bigPlayer.pos.z < pBlockModel[BLOCKTYPE_BOOK000].vtxMin.z + COLLISION)	// 手前の壁にぶつかったとき
			{
				g_bigPlayer.pos.z = pBlockModel[BLOCKTYPE_BOOK000].vtxMin.z + COLLISION;
			}
			else if (g_bigPlayer.pos.z > pBlockModel[BLOCKTYPE_BOOK000].vtxMax.z - COLLISION)	// 奥の壁にぶつかったとき
			{
				g_bigPlayer.pos.z = pBlockModel[BLOCKTYPE_BOOK000].vtxMax.z - COLLISION;
			}
			if (g_bigPlayer.pos.y > 205.0f)	// 頭をぶつけた時
			{
				g_bigPlayer.pos.y = 205.0f;
				g_bigPlayer.move.y = RESET_DATA;
			}
		}
		else if (pGoal->state == GOALSTATE_END)
		{
			if (g_bigPlayer.pos.x > (fSize + COLLISION))	// 左の壁にぶつかったとき
			{
				g_bigPlayer.pos.x = fSize + COLLISION;
			}
			else if (g_bigPlayer.pos.x < (-fSize - COLLISION))	// 右の壁にぶつかったとき
			{
				g_bigPlayer.pos.x = -fSize - COLLISION;
			}
			if (g_bigPlayer.pos.z < -fSize - COLLISION)	// 手前の壁にぶつかったとき
			{
				g_bigPlayer.pos.z = -fSize - COLLISION;
			}
			else if (g_bigPlayer.pos.z > fSize + COLLISION)	// 奥の壁にぶつかったとき
			{
				g_bigPlayer.pos.z = fSize + COLLISION;
			}
		}

		// 最低高度に到達したとき
		if (g_bigPlayer.pos.y < pMeshField->pos.y)
		{
			g_bigPlayer.pos.y = pMeshField->pos.y;
			g_bigPlayer.move.y = RESET_DATA;
			if (g_bigPlayer.bJump == true)
			{
				PlaySound(SE_LANDING);
				SetBigMotion(MOTIONTYPE_LANDING, true, MOVE_NEUTRAL);
				SetVibration(LAND_VIBLATION, LAND_VIBLATION, 10);
				SetMeshRing(D3DXVECTOR3(g_bigPlayer.pos.x, g_bigPlayer.pos.y + 1.0f, g_bigPlayer.pos.z), DEFAULT, RINGTYPE_LANDING, 0.0f, 30.0f, 100);
				SetParticle(PARTICLETYPE_LANDING, g_bigPlayer.pos, COLOR_05fSHADOW, 5);
			}
			g_bigPlayer.bJump = false;
		}

		static bool bLand = false;	// ブロックからの落下を管理

		// 当たり判定
		if (CollisionBlock(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == true ||
			(CollisionPenWall(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == true) ||
			(CollisionDecoration(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == true))
		{ // 着地
			if (g_bigPlayer.bJump == true)
			{
				SetMeshRing(D3DXVECTOR3(g_bigPlayer.pos.x, g_bigPlayer.pos.y + 1.0f + DEFAULT.y, g_bigPlayer.pos.z), DEFAULT, RINGTYPE_LANDING, 0.0f, 30.0f, 100);
				SetParticle(PARTICLETYPE_LANDING, g_bigPlayer.pos, COLOR_05fSHADOW, 5);
				SetBigMotion(MOTIONTYPE_LANDING, false, MOVE_NEUTRAL);
				SetVibration(LAND_VIBLATION, LAND_VIBLATION, 10);
				g_bigPlayer.bMoveOld = false;
				PlaySound(SE_LANDING);
			}
			g_bigPlayer.bJump = false;
			bLand = true;
		}
		else if ((CollisionBlock(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == false && bLand == true) ||
			(CollisionPenWall(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == false && bLand == true) ||
			(CollisionDecoration(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == false && bLand == true))
		{ // ブロックからの落下
			SetBigMotion(MOTIONTYPE_JUMP, true, MOVE_NEUTRAL);
			g_bigPlayer.bJump = true;
			bLand = false;
		}

		// すり抜け防止
		// ペンの壁との当たり判定
		if (CollisionPenWall(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == true && bLand == false)
		{

		}

		// 飾りとの当たり判定
		if (CollisionDecoration(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION_W, -0.0f, -COLLISION_W), D3DXVECTOR3(COLLISION_W, COLLISION_H, COLLISION_W)) == true && bLand == false)
		{

		}

		// カギとの当たり判定
		CollisionKey(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION, -0.0f, -COLLISION), D3DXVECTOR3(COLLISION, COLLISION_H, COLLISION));

		// コインとの当たり判定
		CollisionCoin(&g_bigPlayer.pos, &g_bigPlayer.posOld, &g_bigPlayer.move, D3DXVECTOR3(-COLLISION, -0.0f, -COLLISION), D3DXVECTOR3(COLLISION, COLLISION_H, COLLISION));

		// 移動量の更新
		g_bigPlayer.move.x += (0.0f - g_bigPlayer.move.x) * INERTIA;
		g_bigPlayer.move.y += (0.0f - g_bigPlayer.move.y) * INERTIA_JUMP;
		g_bigPlayer.move.z += (0.0f - g_bigPlayer.move.z) * INERTIA;
	}
	// モーションの更新
	UpdatBigeMotion();

	// オブジェクトとの距離を指定
	float fHeight = DistanceShadow(&g_bigPlayer.pos, DEFAULT, DEFAULT);

	if (g_bigPlayer.bDisp == true)
	{
		// 影の色を指定
		SetShadowColorData(g_bigPlayer.nIdxShadow, g_bigPlayer.pos.y, fHeight);
		// 影の位置を更新
		SetPositionShadow(g_bigPlayer.nIdxShadow, D3DXVECTOR3(g_bigPlayer.pos.x, fHeight, g_bigPlayer.pos.z));


		PrintDebugProc("%s : (%f, %f, %f)", "プレイヤーの位置", g_bigPlayer.pos.x, g_bigPlayer.pos.y, g_bigPlayer.pos.z);
		PrintDebugProc("%s : (%f, %f, %f)", "プレイヤーの移動量", g_bigPlayer.move.x, g_bigPlayer.move.y, g_bigPlayer.move.z);
		PrintDebugProc("%s : (%f)", "プレイヤーの向き", g_bigPlayer.rot.y);

		if (g_bigPlayer.bJump == true)
		{
			PrintDebugProc("%s : %s", "ジャンプ状態", "true");
		}
		else
		{
			PrintDebugProc("%s : %s", "ジャンプ状態", "false");
		}
		PrintDebugProc("%s : %d", "現在のモーション", g_bigPlayer.motionType);
	}
}

//======================================================================================
// 巨大化後のプレイヤーの描画処理
//======================================================================================
void DrawBigPlayer(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ

	if (g_bigPlayer.bDisp == true)
	{
		// ワールドマトリックスの初期化(デフォルトの値にする)
		D3DXMatrixIdentity(&g_bigPlayer.mtxWorld);

		// 向きを反映
		D3DXMatrixRotationYawPitchRoll(&mtxRot, g_bigPlayer.rot.y, g_bigPlayer.rot.x, g_bigPlayer.rot.z);
		D3DXMatrixMultiply(&g_bigPlayer.mtxWorld, &g_bigPlayer.mtxWorld, &mtxRot);

		// 位置を反映
		D3DXMatrixTranslation(&mtxTrans, g_bigPlayer.pos.x, g_bigPlayer.pos.y, g_bigPlayer.pos.z);
		D3DXMatrixMultiply(&g_bigPlayer.mtxWorld, &g_bigPlayer.mtxWorld, &mtxTrans);

		// ワールドマトリックスの設定
		pDevice->SetTransform(D3DTS_WORLD, &g_bigPlayer.mtxWorld);

		// 現在のマテリアルを取得
		pDevice->GetMaterial(&matDef);

		for (int nCntModel = RESET_DATA; nCntModel < g_bigPlayer.nNumModel; nCntModel++)
		{
			D3DXMATRIX	mtxRotModel, mtxTransModel;	// 計算用マトリックス
			D3DXMATRIX	mtxParent;					// 親のマトリックス

			// パーツのワールドマトリックスを初期化
			D3DXMatrixIdentity(&g_bigPlayer.aModel[nCntModel].mtxWorld);

			// パーツの向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRotModel, g_bigPlayer.aModel[nCntModel].rot.y, g_bigPlayer.aModel[nCntModel].rot.x, g_bigPlayer.aModel[nCntModel].rot.z);
			D3DXMatrixMultiply(&g_bigPlayer.aModel[nCntModel].mtxWorld, &g_bigPlayer.aModel[nCntModel].mtxWorld, &mtxRotModel);

			// パーツの位置を反映
			D3DXMatrixTranslation(&mtxTransModel, g_bigPlayer.aModel[nCntModel].pos.x, g_bigPlayer.aModel[nCntModel].pos.y, g_bigPlayer.aModel[nCntModel].pos.z);
			D3DXMatrixMultiply(&g_bigPlayer.aModel[nCntModel].mtxWorld, &g_bigPlayer.aModel[nCntModel].mtxWorld, &mtxTransModel);

			// パーツの親マトリックスを設定
			if (g_bigPlayer.aModel[nCntModel].nIdxModelParent != -1)
			{ // 親モデルがある場合
				mtxParent = g_bigPlayer.aModel[g_bigPlayer.aModel[nCntModel].nIdxModelParent].mtxWorld;
			}
			else
			{ // 親モデルがない場合
				mtxParent = g_bigPlayer.mtxWorld;	// プレイヤーのマトリックスを設定
			}

			// 算出したパーツのワールドマトリックスと親モデルのマトリックスを掛け合わせる
			D3DXMatrixMultiply(&g_bigPlayer.aModel[nCntModel].mtxWorld, &g_bigPlayer.aModel[nCntModel].mtxWorld, &mtxParent);

			// パーツのワールドマトリックスを設定
			pDevice->SetTransform(D3DTS_WORLD, &g_bigPlayer.aModel[nCntModel].mtxWorld);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_bigPlayer.aModel[nCntModel].pBuffMat->GetBufferPointer();

			// マテリアルごとにプレイヤーを描画
			for (int nCntMat = RESET_DATA; nCntMat < (int)g_bigPlayer.aModel[nCntModel].dwNumMat; nCntMat++)
			{
				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				pDevice->SetTexture(0, g_bigPlayer.aModel[nCntModel].apTexture[nCntMat]);

				// プレイヤーパーツの描画
				g_bigPlayer.aModel[nCntModel].pMesh->DrawSubset(nCntMat);
			}

		}
		// 保存していたマテリアルに戻す
		pDevice->SetMaterial(&matDef);
	}
}

//======================================================================================
// 巨大化後のプレイヤーの情報を渡す
//======================================================================================
BigPlayer* GetBigPlayer(void)
{
	return &g_bigPlayer;
}

//======================================================================================
// モーションの初期化処理
//======================================================================================
void InitBigMotion(void)
{
	// NUTORAL[0]
	g_bigPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].aKeyInfo[0] = g_aKeyNeutral[0];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].aKeyInfo[1] = g_aKeyNeutral[1];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].bLoop = true;	// ループあり
	g_bigPlayer.aMotionInfo[MOTIONTYPE_NEUTRAL].nNumKey = 2;	// キーの総数

	// MOVE[1]
	g_bigPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[0] = g_aKeyMove[0];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[1] = g_aKeyMove[1];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[2] = g_aKeyMove[2];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_MOVE].aKeyInfo[3] = g_aKeyMove[3];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_MOVE].bLoop = true;	// ループあり
	g_bigPlayer.aMotionInfo[MOTIONTYPE_MOVE].nNumKey = 4;	// キーの総数

	// ACTION[2]
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[0] = g_aKeyAction[0];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[1] = g_aKeyAction[1];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[2] = g_aKeyAction[2];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[3] = g_aKeyAction[3];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[4] = g_aKeyAction[4];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].aKeyInfo[5] = g_aKeyAction[5];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].bLoop = false;	// ループなし
	g_bigPlayer.aMotionInfo[MOTIONTYPE_ACTION].nNumKey = 6;		// キーの総数

	// JUMP[3]
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[0] = g_aKeyJump[0];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[1] = g_aKeyJump[1];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[2] = g_aKeyJump[2];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[3] = g_aKeyJump[3];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[4] = g_aKeyJump[4];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].aKeyInfo[5] = g_aKeyJump[5];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].bLoop = false;	// ループなし
	g_bigPlayer.aMotionInfo[MOTIONTYPE_JUMP].nNumKey = 6;	// キーの総数

	// LANDING[4]
	g_bigPlayer.aMotionInfo[MOTIONTYPE_LANDING].aKeyInfo[0] = g_aKeyLanding[0];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_LANDING].aKeyInfo[1] = g_aKeyLanding[1];
	g_bigPlayer.aMotionInfo[MOTIONTYPE_LANDING].bLoop = false;	// ループあり
	g_bigPlayer.aMotionInfo[MOTIONTYPE_LANDING].nNumKey = 2;	// キーの総数
}

//======================================================================================
// モーションの更新処理
//======================================================================================
void UpdatBigeMotion(void)
{
	// 全モデル(パーツ)ごとに位置、向きを更新
	// fDiffKeyは現在のキーと次のキーとの差分を取得
	// fRateKeyは現在のキーが何フレーム処理されたかの割合を取得
	for (int nCntModel = RESET_DATA; nCntModel < g_bigPlayer.nNumModel; nCntModel++)
	{
		KEY Key = g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].aKeyInfo[g_bigPlayer.nKey].aKey[nCntModel];													// 現在のキー
		KEY KeyNext = g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].aKeyInfo[(g_bigPlayer.nKey + 1) % g_bigPlayer.nNumKey].aKey[nCntModel];						// 次のフレームのキー
		KEY KeyBlend = g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].aKeyInfo[g_bigPlayer.nKeyBlend].aKey[nCntModel];											// ブレンドモーションの現在のキー
		KEY KeyNextBlend = g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].aKeyInfo[(g_bigPlayer.nKeyBlend + 1) % g_bigPlayer.nNumKeyBlend].aKey[nCntModel];		// ブレンドモーションの次のキー
		float fRateKey = (float)g_bigPlayer.nCounterMotion / (float)g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].aKeyInfo[g_bigPlayer.nKey].nFrame;					// 現在のモーションカウンター / 現在の再生フレーム
		float fRateKeyBlend = (float)g_bigPlayer.nCounterMotionBlend / (float)g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].aKeyInfo[g_bigPlayer.nKeyBlend].nFrame;	// ブレンドモーションカウンター / ブレンドモーションフレーム
		float fRateBlend = (float)g_bigPlayer.nCounterBlend / (float)g_bigPlayer.nFrameBlend;	// ブレンドフレームを処理している比率
		float fDiffKey = 0.0f;	// 現在のモーションの次のキーと現在のキーの差分
		float fDiffKeyBlend = 0.0f;	// ブレンドモーションの次のキーと現在のキーの差分
		float fDiffBrend = 0.0f;	// 現在のモーションとブレンドモーションとの差分
		float fPosXCurrent = 0.0f;	// 現在のX座標の位置を格納
		float fPosYCurrent = 0.0f;	// 現在のY座標の位置を格納
		float fPosZCurrent = 0.0f;	// 現在のZ座標の位置を格納
		float fRotXCurrent = 0.0f;	// 現在のX座標の角度を格納
		float fRotYCurrent = 0.0f;	// 現在のY座標の角度を格納
		float fRotZCurrent = 0.0f;	// 現在のZ座標の角度を格納
		float fPosXBlend = 0.0f;	// ブレンドモーションのX座標の位置を格納
		float fPosYBlend = 0.0f;	// ブレンドモーションのY座標の位置を格納
		float fPosZBlend = 0.0f;	// ブレンドモーションのZ座標の位置を格納
		float fRotXBlend = 0.0f;	// ブレンドモーションのX座標の角度を格納
		float fRotYBlend = 0.0f;	// ブレンドモーションのY座標の角度を格納
		float fRotZBlend = 0.0f;	// ブレンドモーションのZ座標の角度を格納
		float fPosX = 0.0f;	// 求める値[X座標の位置]
		float fPosY = 0.0f; // 求める値[Y座標の位置]
		float fPosZ = 0.0f; // 求める値[Z座標の位置]
		float fRotX = 0.0f; // 求める値[X座標の角度]
		float fRotY = 0.0f; // 求める値[Y座標の角度]
		float fRotZ = 0.0f; // 求める値[Z座標の角度]

		if (g_bigPlayer.bBlendMotion == true)	// ブレンド有の場合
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
			// 現在のモーション情報
			fDiffKey = KeyNext.fRotZ - Key.fRotZ;
			fRotZCurrent = Key.fRotZ + (fDiffKey * fRateKey);
			// 角度補正
			fRotZCurrent = AngleCorrection(fRotZCurrent);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fRotZ - KeyBlend.fRotZ;
			fDiffKeyBlend = AngleCorrection(fDiffKeyBlend);
			fRotZBlend = KeyBlend.fRotZ + (fDiffKeyBlend * fRateKeyBlend);
			// 差分を求め、位置を求める
			fDiffBrend = fRotZBlend - fRotZCurrent;
			fRotZ = fRotZCurrent + (fDiffBrend * fRateBlend);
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
		g_bigPlayer.aModel[nCntModel].pos.x = fPosX + g_bigPlayer.aOffSet[nCntModel].x;
		g_bigPlayer.aModel[nCntModel].pos.y = fPosY + g_bigPlayer.aOffSet[nCntModel].y;
		g_bigPlayer.aModel[nCntModel].pos.z = fPosZ + g_bigPlayer.aOffSet[nCntModel].z;

		// モデルの角度を更新
		g_bigPlayer.aModel[nCntModel].rot.x = fRotX + g_bigPlayer.aOffSetRot[nCntModel].x;
		g_bigPlayer.aModel[nCntModel].rot.y = fRotY + g_bigPlayer.aOffSetRot[nCntModel].y;
		g_bigPlayer.aModel[nCntModel].rot.z = fRotZ + g_bigPlayer.aOffSetRot[nCntModel].z;

		// 角度補正
		g_bigPlayer.aModel[nCntModel].rot.x = AngleCorrection(g_bigPlayer.aModel[nCntModel].rot.x);
		g_bigPlayer.aModel[nCntModel].rot.y = AngleCorrection(g_bigPlayer.aModel[nCntModel].rot.y);
		g_bigPlayer.aModel[nCntModel].rot.z = AngleCorrection(g_bigPlayer.aModel[nCntModel].rot.z);

		if (g_bigPlayer.bDisp == true)
		{
			PrintDebugProc("%s%d%s : (%f, %f, %f)", "モデル[", nCntModel, "]の位置", g_bigPlayer.aModel[nCntModel].pos.x, g_bigPlayer.aModel[nCntModel].pos.y, g_bigPlayer.aModel[nCntModel].pos.z);
			PrintDebugProc("%s%d%s : (%f, %f, %f)", "モデル[", nCntModel, "]の角度", g_bigPlayer.aModel[nCntModel].rot.x, g_bigPlayer.aModel[nCntModel].rot.y, g_bigPlayer.aModel[nCntModel].rot.z);
		}
	}
	
	Goal* pGoal = GetGoal();

	if (g_bigPlayer.bBlendMotion == true)
	{
		// ブレンドモーションカウンターを加算
		if (pGoal->state == GOALSTATE_END)	// ゴール後はカウンターを2倍にする
		{
			g_bigPlayer.nCounterMotionBlend += 2;
		}
		else
		{
			g_bigPlayer.nCounterMotionBlend++;
		}
		
		if (g_bigPlayer.nCounterMotionBlend >= g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].aKeyInfo[g_bigPlayer.nKeyBlend].nFrame)
		{
			g_bigPlayer.nKeyBlend++;
			g_bigPlayer.nCounterMotionBlend = RESET_DATA;
			g_bigPlayer.nKeyBlend = g_bigPlayer.nKeyBlend % g_bigPlayer.nNumKeyBlend;
		}

		g_bigPlayer.nCounterBlend++;	// ブレンドカウンターを加算
		if (g_bigPlayer.nCounterBlend >= g_bigPlayer.nFrameBlend)
		{
			g_bigPlayer.bBlendMotion = false;
			g_bigPlayer.bFinishMotion = false;
			g_bigPlayer.nCounterBlend = RESET_DATA;
			g_bigPlayer.motionType = g_bigPlayer.motionTypeBlend;
			g_bigPlayer.bLoopMotion = g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].bLoop;
			g_bigPlayer.nNumKey = (int)g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].nNumKey;
			g_bigPlayer.nKey = g_bigPlayer.nKeyBlend;
			g_bigPlayer.nCounterMotion = g_bigPlayer.nCounterMotionBlend;
		}
	}
	else
	{	// ブレンド無
		// ブレンドモーションカウンターを加算
		if (pGoal->state == GOALSTATE_END)
		{
			g_bigPlayer.nCounterMotion += 2;
		}
		else
		{
			g_bigPlayer.nCounterMotion++;
		}
		if (g_bigPlayer.nCounterMotion >= g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].aKeyInfo[g_bigPlayer.nKey].nFrame)
		{
			g_bigPlayer.nCounterMotion = RESET_DATA;
			g_bigPlayer.nKey++;
			if (g_bigPlayer.bLoopMotion == false && g_bigPlayer.nKey + 1 >= g_bigPlayer.nNumKey)
			{
				if (g_bigPlayer.motionType == MOTIONTYPE_ACTION)
				{
					SetBigMotion(MOTIONTYPE_NEUTRAL, true, MOVE_NEUTRAL);
					g_bigPlayer.bMoveOld = false;
					g_bigPlayer.bMove = false;
				}
				else if (g_bigPlayer.motionType == MOTIONTYPE_LANDING)
				{
					SetBigMotion(MOTIONTYPE_NEUTRAL, true, MOVE_NEUTRAL);
					g_bigPlayer.bMoveOld = false;
					g_bigPlayer.bMove = false;
				}
			}
			g_bigPlayer.nKey = g_bigPlayer.nKey % g_bigPlayer.nNumKey;
		}
		if (g_bigPlayer.motionType == MOTIONTYPE_JUMP && g_bigPlayer.nKey >= 5)
		{
			g_bigPlayer.nKey = 5;
			g_bigPlayer.nCounterMotion = RESET_DATA;
		}
	}

	if (g_bigPlayer.motionType == MOTIONTYPE_MOVE &&	// 移動モーション
		g_bigPlayer.nKey % 2 == RESET_DATA &&			// 既定のキー
		g_bigPlayer.nCounterMotion == RESET_DATA)		// ちょうどモーションが切り替わる
	{
		SetEffect(g_bigPlayer.pos, DEFAULT, COLOR_05fSHADOW, EFFECTTYPE_MOVING, 0.0f, 20, 10.0f);
	}
	else if (g_bigPlayer.motionType == MOTIONTYPE_JUMP)
	{
		SetEffect(D3DXVECTOR3(g_bigPlayer.pos.x, g_bigPlayer.pos.y + 20.0f, g_bigPlayer.pos.z), DEFAULT, COLOR_ORANGE, EFFECTTYPE_EXPLOSION, 0.0f, 20, 20.0f);
	}

	if (g_bigPlayer.bDisp == true)
	{
		PrintDebugProc("%s : %d", "現在のキー", g_bigPlayer.nKey);
		PrintDebugProc("%s : %d", "キーカウンター", g_bigPlayer.nCounterMotion);
		if (g_bigPlayer.bLoopMotion == true)
		{
			PrintDebugProc("%s : %s", "ループ状態", "true");
		}
		else
		{
			PrintDebugProc("%s : %s", "ループ状態", "false");
		}
		if (g_bigPlayer.bBlendMotion == true)
		{
			PrintDebugProc("%s : %s", "ブレンドモーション", "true");
			PrintDebugProc("%s : %d", "ブレンドモーションの種類", g_bigPlayer.motionTypeBlend);
			PrintDebugProc("%s : %d", "ブレンドカウンター", g_bigPlayer.nCounterBlend);
			PrintDebugProc("%s : %d", "処理するフレーム数", g_bigPlayer.nFrameBlend);
		}
		else
		{
			PrintDebugProc("%s : %s", "ブレンドモーション", "false");
		}
	}
}

//======================================================================================
// モーションの設定
//======================================================================================
void SetBigMotion(MOTIONTYPE type, bool bBlendMotion, int nFrameBlend)
{
	g_bigPlayer.bBlendMotion = bBlendMotion;
	if (g_bigPlayer.bBlendMotion == true)
	{
		g_bigPlayer.motionTypeBlend = type;
		g_bigPlayer.nFrameBlend = nFrameBlend;
		g_bigPlayer.nNumKeyBlend = g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].nNumKey;
		g_bigPlayer.nKeyBlend = 0;

		g_bigPlayer.bLoopMotionBlend = g_bigPlayer.aMotionInfo[g_bigPlayer.motionTypeBlend].bLoop;
		g_bigPlayer.nCounterMotionBlend = RESET_DATA;
		g_bigPlayer.nCounterBlend = RESET_DATA;
	}
	else
	{
		g_bigPlayer.motionType = type;
		g_bigPlayer.nNumKey = g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].nNumKey;
		g_bigPlayer.nKey = 0;
		g_bigPlayer.nCounterMotion = RESET_DATA;
		g_bigPlayer.bLoopMotion = g_bigPlayer.aMotionInfo[g_bigPlayer.motionType].bLoop;

		// 巨大化後のプレイヤーのオフセット情報を設定
		SetBigPlayerOffset();
	}
}

//======================================================================================
// 巨大化後のプレイヤーの設置
//======================================================================================
void SetBigPlayer(void)
{
	Player* pPlayer = GetPlayer();

	g_bigPlayer.pos					= pPlayer->pos;
	g_bigPlayer.posOld				= pPlayer->posOld;
	g_bigPlayer.move				= pPlayer->move;
	g_bigPlayer.rot					= pPlayer->rot;
	g_bigPlayer.rotDest				= pPlayer->rotDest;
	g_bigPlayer.nIdxShadow			= pPlayer->nIdxShadow;
	g_bigPlayer.bJump				= pPlayer->bJump;
	g_bigPlayer.bMove				= pPlayer->bMove;
	g_bigPlayer.bMoveOld			= pPlayer->bMoveOld;
	g_bigPlayer.bRedKey				= pPlayer->bRedKey;
	g_bigPlayer.bGreenKey			= pPlayer->bGreenKey;
	g_bigPlayer.bCyanKey			= pPlayer->bCyanKey;
	g_bigPlayer.bDisp				= false;
	g_bigPlayer.state				= BIGPLAYERSTATE_GOAL;
	g_bigPlayer.nCounterState		= 20;
	g_bigPlayer.fMove				= pPlayer->fMove;
	g_bigPlayer.fInertia			= pPlayer->fInertia;
	g_bigPlayer.nNumMotion			= pPlayer->nNumMotion;
	g_bigPlayer.motionType			= pPlayer->motionType;
	g_bigPlayer.bLoopMotion			= pPlayer->bLoopMotion;
	g_bigPlayer.nNumKey				= pPlayer->nNumKey;
	g_bigPlayer.nKey				= pPlayer->nKey;
	g_bigPlayer.nCounterMotion		= pPlayer->nCounterMotion;
	g_bigPlayer.nNumModel			= pPlayer->nNumModel;
	g_bigPlayer.bFinishMotion		= pPlayer->bFinishMotion;
	g_bigPlayer.bBlendMotion		= pPlayer->bBlendMotion;
	g_bigPlayer.motionTypeBlend		= pPlayer->motionTypeBlend;
	g_bigPlayer.bLoopMotionBlend	= pPlayer->bLoopMotionBlend;
	g_bigPlayer.nNumKeyBlend		= pPlayer->nNumKeyBlend;
	g_bigPlayer.nKeyBlend			= pPlayer->nKeyBlend;
	g_bigPlayer.nCounterMotionBlend = pPlayer->nCounterMotionBlend;
	g_bigPlayer.nFrameBlend			= pPlayer->nFrameBlend;
	g_bigPlayer.nCounterBlend		= pPlayer->nCounterBlend;
}

//======================================================================================
// 巨大化後のプレイヤーのオフセット情報を設定
//======================================================================================
void SetBigPlayerOffset(void)
{
	// 頭[0]の情報を設定
	g_bigPlayer.aModel[0].nIdxModelParent = -1;
	g_bigPlayer.aModel[0].pos = D3DXVECTOR3(0.0f, 29.25f, 0.0f);
	g_bigPlayer.aOffSet[0] = g_bigPlayer.aModel[0].pos;
	g_bigPlayer.aModel[0].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_bigPlayer.aOffSetRot[0] = g_bigPlayer.aModel[0].rot;
	// 左腕[1]の情報を設定
	g_bigPlayer.aModel[1].nIdxModelParent = 0;
	g_bigPlayer.aModel[1].pos = D3DXVECTOR3(18.75f, -3.0f, 0.0f);
	g_bigPlayer.aOffSet[1] = g_bigPlayer.aModel[1].pos;
	g_bigPlayer.aModel[1].rot = D3DXVECTOR3(0.0f, 0.0f, 4.75f);
	g_bigPlayer.aOffSetRot[1] = g_bigPlayer.aModel[1].rot;
	// 右腕[2]の情報を設定
	g_bigPlayer.aModel[2].nIdxModelParent = 0;
	g_bigPlayer.aModel[2].pos = D3DXVECTOR3(-18.75f, -3.0f, 0.0f);
	g_bigPlayer.aOffSet[2] = g_bigPlayer.aModel[2].pos;
	g_bigPlayer.aModel[2].rot = D3DXVECTOR3(0.0f, 0.0f, -4.75f);
	g_bigPlayer.aOffSetRot[2] = g_bigPlayer.aModel[2].rot;
	// 左足[3]の情報を設定
	g_bigPlayer.aModel[3].nIdxModelParent = 0;
	g_bigPlayer.aModel[3].pos = D3DXVECTOR3(7.5f, -18.75f, 0.0f);
	g_bigPlayer.aOffSet[3] = g_bigPlayer.aModel[3].pos;
	g_bigPlayer.aModel[3].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_bigPlayer.aOffSetRot[3] = g_bigPlayer.aModel[3].rot;
	// 右足[4]の情報を設定
	g_bigPlayer.aModel[4].nIdxModelParent = 0;
	g_bigPlayer.aModel[4].pos = D3DXVECTOR3(-7.5f, -18.75f, 0.0f);
	g_bigPlayer.aOffSet[4] = g_bigPlayer.aModel[4].pos;
	g_bigPlayer.aModel[4].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_bigPlayer.aOffSetRot[4] = g_bigPlayer.aModel[4].rot;
}
