//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[goal.cpp]
//
//======================================================================================
#include "main.h"
#include "player.h"
#include "calculation.h"
#include "debugproc.h"
#include "goalmodel.h"
#include "effect.h"
#include "particle.h"
#include "score.h"
#include "block.h"
#include "shadow.h"
#include "goal.h"
#include "input.h"
#include "camera.h"
#include "color.h"
#include "sound.h"
#include "timer.h"

// マクロ定義
#define GOAL_SIZE	(20.0f)	// ゴールの大きさ
#define GOAL_HEIGHT	(50.0f)	// ゴールの高さ
#define SHADOW		(20.0f)	// 影の大きさ
#define POS			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))		// ゴールの位置
#define DEFAULT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))		// xyzが0.0fの場合
#define NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))		// 基本の法線

// グローバル変数
Goal g_goal;	// ゴールの情報を格納
int g_nCounterVibration;	// バイブレーション間隔のカウント

// モデルの読み込み
const char* c_apFilenameGoalModel[MAX_GOALMODEL] =
{
	"data\\MODEL\\goal\\goal_000.x",	// 本体[0]
	"data\\MODEL\\goal\\goal_001.x",	// 留め具[1]
};

// キー情報
static GOALKEY_INFO g_aGoalKeyNeutral[]	// NEUTORAL[0]
{
	// KEY0
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.25f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ1

	 // KEY1
	{40,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f, -0.25f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ1
};

// キー情報
static GOALKEY_INFO g_aGoalKeyAction[]	// ACTION[1]
{
	// KEY0
	{60,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ1

	 // KEY1
	{60,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  10.00f,  0.00f,	 0.00f,  0.00f,  0.00f}}},	// パーツ1

	  // KEY1
	{60,	// 再生フレーム
	{{0.00f,  0.00f,  0.00f,	 0.00f,  0.00f,  0.00f},	// パーツ0
	 {0.00f,  10.00f,  0.00f,	 0.00f,  D3DX_PI,  0.00f}}},	// パーツ1
};

//======================================================================================
// ゴールの初期化処理
//======================================================================================
void InitGoal(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ

	// モーションの初期化処理
	InitGoalMotion();

	// 初期化
	g_goal.pos					= POS;					// 位置
	g_goal.posOld				= DEFAULT;				// 前回の位置
	g_goal.move					= DEFAULT;				// 移動量
	g_goal.rot					= DEFAULT;				// 向き
	g_goal.rotDest				= DEFAULT;				// 目的の向き
	g_goal.nIdxShadow			= -1;					// 影のインデックス(NULL)
	g_goal.bDisp				= false;				// 表示状態
	g_goal.state				= GOALSTATE_NOTGOAL;	// ゴール状態を管理
	g_goal.nNumMotion			= GOALMOTION_TYPE_MAX;								// モーションの総数を設定
	g_goal.motionType			= GOALMOTION_TYPE_NEUTRAL;							// 現在のモーション(待機)
	g_goal.bLoopMotion			= g_goal.aMotionInfo[g_goal.motionType].bLoop;		// モーションのループを管理
	g_goal.nNumKey				= g_goal.aMotionInfo[g_goal.motionType].nNumKey;	// キーの総数
	g_goal.nKey					= RESET_DATA;										// 現在実行されているキー
	g_goal.nCounterMotion		= RESET_DATA;										// キーモーションカウンター
	g_goal.nNumModel			= MAX_GOALMODEL;									// 使用されているモデル数
	g_goal.bFinishMotion		= false;	// モーションが終了していない
	g_goal.bBlendMotion			= false;	// ブレンドモーションを行わない
	g_goal.motionTypeBlend		= GOALMOTION_TYPE_NEUTRAL;	// ブレンドモーションの種類
	g_goal.bLoopMotionBlend		= g_goal.aMotionInfo[g_goal.motionTypeBlend].bLoop;		// ブレンドモーションのループを管理
	g_goal.nNumKeyBlend			= g_goal.aMotionInfo[g_goal.motionTypeBlend].nNumKey;	// ブレンドモーションのキー総数
	g_goal.nKeyBlend			= RESET_DATA;	// ブレンドモーションの実行されているキー
	g_goal.nCounterMotionBlend	= RESET_DATA;	// ブレンドモーションキーカウンター
	g_goal.nFrameBlend			= RESET_DATA;	// 何フレームかけてブレンドモーションを行うか
	g_goal.nCounterBlend		= RESET_DATA;	// ブレンドカウンター

	for (int nCntModel = RESET_DATA; nCntModel < MAX_GOALMODEL; nCntModel++)
	{
		// Xファイルの読み込み
		D3DXLoadMeshFromX(c_apFilenameGoalModel[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_goal.aModel[nCntModel].pBuffMat, NULL, &g_goal.aModel[nCntModel].dwNumMat, &g_goal.aModel[nCntModel].pMesh);
	
		// 頂点数を取得
		nNumVtx = g_goal.aModel[nCntModel].pMesh->GetNumVertices();
		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_goal.aModel[nCntModel].pMesh->GetFVF());
	
		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_goal.aModel[nCntModel].pBuffMat->GetBufferPointer();

		for (int nCntMat = RESET_DATA; nCntMat < (int)g_goal.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				// テクスチャの読み込み
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_goal.aModel[nCntModel].apTexture[nCntMat]);
			}
		}
	
	}

	// 本体[0]の情報を設定
	g_goal.aModel[0].nIdxModelParent = -1;
	g_goal.aModel[0].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_goal.aOffSet[0] = g_goal.aModel[0].pos;
	g_goal.aModel[0].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_goal.aOffSetRot[0] = g_goal.aModel[0].rot;
	// 留め具[1]の情報を設定
	g_goal.aModel[1].nIdxModelParent = 0;
	g_goal.aModel[1].pos = D3DXVECTOR3(-8.0f, 0.0f, 0.0f);
	g_goal.aOffSet[1] = g_goal.aModel[1].pos;
	g_goal.aModel[1].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_goal.aOffSetRot[1] = g_goal.aModel[1].rot;
}

//======================================================================================
// ゴールの終了処理
//======================================================================================
void UninitGoal(void)
{
	for (int nCntModel = RESET_DATA; nCntModel < g_goal.nNumModel; nCntModel++)
	{
		// メッシュの破棄
		if (g_goal.aModel[nCntModel].pMesh != NULL)
		{
			g_goal.aModel[nCntModel].pMesh->Release();
			g_goal.aModel[nCntModel].pMesh = NULL;
		}

		// テクスチャの破棄
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_goal.aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_goal.aModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_goal.aModel[nCntModel].apTexture[nCntMat]->Release();
				g_goal.aModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}

		// マテリアルの破棄
		if (g_goal.aModel[nCntModel].pBuffMat != NULL)
		{
			g_goal.aModel[nCntModel].pBuffMat->Release();
			g_goal.aModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// ゴールの更新処理
//======================================================================================
void UpdateGoal(void)
{
	Player* pPlayer = GetPlayer();

	if (g_goal.bDisp == true)
	{
		// プレイヤーが条件を満たした状態で一定の範囲内に入った場合、ゴール状態にする
		if (pPlayer->pos.x >= g_goal.pos.x - GOAL_SIZE &&		// ゴール左端より右側にいる
			pPlayer->pos.x <= g_goal.pos.x + GOAL_SIZE &&		// ゴール右端より左側にいる
			pPlayer->pos.y >= g_goal.pos.y - GOAL_HEIGHT &&		// ゴール下端より上にいる
			pPlayer->pos.y <= g_goal.pos.y + GOAL_HEIGHT &&		// ゴール上端より下にいる
			pPlayer->pos.z <= g_goal.pos.z + GOAL_SIZE &&		// ゴール奥より手前にいる
			pPlayer->pos.z >= g_goal.pos.z - GOAL_SIZE &&		// ゴール手前より奥にいる
			pPlayer->bRedKey == true && pPlayer->bGreenKey == true && pPlayer->bCyanKey == true &&			// 全ての鍵を取得している
			g_goal.state == GOALSTATE_NOTGOAL &&															// ゴール状態でない
			(pPlayer->motionType == MOTIONTYPE_MOVE || pPlayer->motionType == MOTIONTYPE_NEUTRAL ||			// 待機/移動モーション中である
			pPlayer->motionTypeBlend == MOTIONTYPE_MOVE || pPlayer->motionTypeBlend == MOTIONTYPE_NEUTRAL))
		{
			PlaySound(SE_KEY);
			SetGoalMotion(GOALMOTION_TYPE_ACTION, true, 5);
			SetVibration(40000, 40000, 90);
			SetMotion(MOTIONTYPE_ACTION, true, 5);
			g_goal.state = GOALSTATE_GOAL;
		}

		// モーションの更新
		UpdateGoalMotion();

		PrintDebugProc("%s : (%f, %f, %f)", "カギの位置", g_goal.pos.x, g_goal.pos.y, g_goal.pos.z);

		// オブジェクトとの距離を指定
		float fHeight = DistanceShadow(&g_goal.pos, DEFAULT, DEFAULT);
		
		// 影の色を指定
		SetShadowColorData(g_goal.nIdxShadow, g_goal.pos.y, fHeight);
		
		// 影の位置を更新
		SetPositionShadow(g_goal.nIdxShadow, D3DXVECTOR3(g_goal.pos.x, fHeight, g_goal.pos.z));
	}
}

//======================================================================================
// ゴールの描画処理
//======================================================================================
void DrawGoal(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ

	if (g_goal.bDisp == true)
	{
		// ワールドマトリックスの初期化(デフォルトの値にする)
		D3DXMatrixIdentity(&g_goal.mtxWorld);

		// 向きを反映
		D3DXMatrixRotationYawPitchRoll(&mtxRot, g_goal.rot.y, g_goal.rot.x, g_goal.rot.z);
		D3DXMatrixMultiply(&g_goal.mtxWorld, &g_goal.mtxWorld, &mtxRot);

		// 位置を反映
		D3DXMatrixTranslation(&mtxTrans, g_goal.pos.x, g_goal.pos.y, g_goal.pos.z);
		D3DXMatrixMultiply(&g_goal.mtxWorld, &g_goal.mtxWorld, &mtxTrans);

		// ワールドマトリックスの設定
		pDevice->SetTransform(D3DTS_WORLD, &g_goal.mtxWorld);

		// 現在のマテリアルを取得
		pDevice->GetMaterial(&matDef);

		for (int nCntModel = RESET_DATA; nCntModel < g_goal.nNumModel; nCntModel++)
		{
			D3DXMATRIX	mtxRotModel, mtxTransModel;	// 計算用マトリックス
			D3DXMATRIX	mtxParent;					// 親のマトリックス

			// パーツのワールドマトリックスを初期化
			D3DXMatrixIdentity(&g_goal.aModel[nCntModel].mtxWorld);

			// パーツの向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRotModel, g_goal.aModel[nCntModel].rot.y, g_goal.aModel[nCntModel].rot.x, g_goal.aModel[nCntModel].rot.z);
			D3DXMatrixMultiply(&g_goal.aModel[nCntModel].mtxWorld, &g_goal.aModel[nCntModel].mtxWorld, &mtxRotModel);

			// パーツの位置を反映
			D3DXMatrixTranslation(&mtxTransModel, g_goal.aModel[nCntModel].pos.x, g_goal.aModel[nCntModel].pos.y, g_goal.aModel[nCntModel].pos.z);
			D3DXMatrixMultiply(&g_goal.aModel[nCntModel].mtxWorld, &g_goal.aModel[nCntModel].mtxWorld, &mtxTransModel);

			// パーツの親マトリックスを設定
			if (g_goal.aModel[nCntModel].nIdxModelParent != -1)
			{ // 親モデルがある場合
				mtxParent = g_goal.aModel[g_goal.aModel[nCntModel].nIdxModelParent].mtxWorld;
			}
			else
			{ // 親モデルがない場合
				mtxParent = g_goal.mtxWorld;	// プレイヤーのマトリックスを設定
			}

			// 算出したパーツのワールドマトリックスと親モデルのマトリックスを掛け合わせる
			D3DXMatrixMultiply(&g_goal.aModel[nCntModel].mtxWorld, &g_goal.aModel[nCntModel].mtxWorld, &mtxParent);

			// パーツのワールドマトリックスを設定
			pDevice->SetTransform(D3DTS_WORLD, &g_goal.aModel[nCntModel].mtxWorld);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_goal.aModel[nCntModel].pBuffMat->GetBufferPointer();

			// マテリアルごとにプレイヤーを描画
			for (int nCntMat = RESET_DATA; nCntMat < (int)g_goal.aModel[nCntModel].dwNumMat; nCntMat++)
			{
				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				pDevice->SetTexture(0, g_goal.aModel[nCntModel].apTexture[nCntMat]);

				// プレイヤーパーツの描画
				g_goal.aModel[nCntModel].pMesh->DrawSubset(nCntMat);
			}

		}
		// 保存していたマテリアルに戻す
		pDevice->SetMaterial(&matDef);
	}
}

//======================================================================================
// ゴールの情報を渡す
//======================================================================================
Goal* GetGoal(void)
{
	return &g_goal;
}

//======================================================================================
// モーションの初期化処理
//======================================================================================
void InitGoalMotion(void)
{
	// NUTORAL[0]
	g_goal.aMotionInfo[GOALMOTION_TYPE_NEUTRAL].aKeyInfo[0] = g_aGoalKeyNeutral[0];
	g_goal.aMotionInfo[GOALMOTION_TYPE_NEUTRAL].aKeyInfo[1] = g_aGoalKeyNeutral[1];
	g_goal.aMotionInfo[GOALMOTION_TYPE_NEUTRAL].bLoop = true;	// ループあり
	g_goal.aMotionInfo[GOALMOTION_TYPE_NEUTRAL].nNumKey = 2;	// キーの総数

	// ACTION[2]
	g_goal.aMotionInfo[GOALMOTION_TYPE_ACTION].aKeyInfo[0] = g_aGoalKeyAction[0];
	g_goal.aMotionInfo[GOALMOTION_TYPE_ACTION].aKeyInfo[1] = g_aGoalKeyAction[1];
	g_goal.aMotionInfo[GOALMOTION_TYPE_ACTION].aKeyInfo[2] = g_aGoalKeyAction[2];

	g_goal.aMotionInfo[GOALMOTION_TYPE_ACTION].bLoop = false;	// ループなし
	g_goal.aMotionInfo[GOALMOTION_TYPE_ACTION].nNumKey = 3;		// キーの総数
}

//======================================================================================
// モーションの更新処理
//======================================================================================
void UpdateGoalMotion(void)
{
	// 全モデル(パーツ)ごとに位置、向きを更新
	// fDiffKeyは現在のキーと次のキーとの差分を取得
	// fRateKeyは現在のキーが何フレーム処理されたかの割合を取得
	for (int nCntModel = RESET_DATA; nCntModel < g_goal.nNumModel; nCntModel++)
	{
		GOALKEY Key = g_goal.aMotionInfo[g_goal.motionType].aKeyInfo[g_goal.nKey].aKey[nCntModel];												// 現在のキー
		GOALKEY KeyNext = g_goal.aMotionInfo[g_goal.motionType].aKeyInfo[(g_goal.nKey + 1) % g_goal.nNumKey].aKey[nCntModel];						// 次のフレームのキー
		GOALKEY KeyBlend = g_goal.aMotionInfo[g_goal.motionTypeBlend].aKeyInfo[g_goal.nKeyBlend].aKey[nCntModel];										// ブレンドモーションの現在のキー
		GOALKEY KeyNextBlend = g_goal.aMotionInfo[g_goal.motionTypeBlend].aKeyInfo[(g_goal.nKeyBlend + 1) % g_goal.nNumKeyBlend].aKey[nCntModel];		// ブレンドモーションの次のキー
		float	fRateKey = (float)g_goal.nCounterMotion / (float)g_goal.aMotionInfo[g_goal.motionType].aKeyInfo[g_goal.nKey].nFrame;					// 現在のモーションカウンター / 現在の再生フレーム
		float	fRateKeyBlend = (float)g_goal.nCounterMotionBlend / (float)g_goal.aMotionInfo[g_goal.motionTypeBlend].aKeyInfo[g_goal.nKeyBlend].nFrame;	// ブレンドモーションカウンター / ブレンドモーションフレーム
		float	fRateBlend = (float)g_goal.nCounterBlend / (float)g_goal.nFrameBlend;	// ブレンドフレームを処理している比率
		float	fDiffKey = 0.0f;	// 現在のモーションの次のキーと現在のキーの差分
		float	fDiffKeyBlend = 0.0f;	// ブレンドモーションの次のキーと現在のキーの差分
		float	fDiffBrend = 0.0f;	// 現在のモーションとブレンドモーションとの差分
		float	fPosXCurrent = 0.0f;	// 現在のX座標の位置を格納
		float	fPosYCurrent = 0.0f;	// 現在のY座標の位置を格納
		float	fPosZCurrent = 0.0f;	// 現在のZ座標の位置を格納
		float	fRotXCurrent = 0.0f;	// 現在のX座標の角度を格納
		float	fRotYCurrent = 0.0f;	// 現在のY座標の角度を格納
		float	fRotZCurrent = 0.0f;	// 現在のZ座標の角度を格納
		float	fPosXBlend = 0.0f;	// ブレンドモーションのX座標の位置を格納
		float	fPosYBlend = 0.0f;	// ブレンドモーションのY座標の位置を格納
		float	fPosZBlend = 0.0f;	// ブレンドモーションのZ座標の位置を格納
		float	fRotXBlend = 0.0f;	// ブレンドモーションのX座標の角度を格納
		float	fRotYBlend = 0.0f;	// ブレンドモーションのY座標の角度を格納
		float	fRotZBlend = 0.0f;	// ブレンドモーションのZ座標の角度を格納
		float	fPosX = 0.0f;	// 求める値[X座標の位置]
		float	fPosY = 0.0f; // 求める値[Y座標の位置]
		float	fPosZ = 0.0f; // 求める値[Z座標の位置]
		float	fRotX = 0.0f; // 求める値[X座標の角度]
		float	fRotY = 0.0f; // 求める値[Y座標の角度]
		float	fRotZ = 0.0f; // 求める値[Z座標の角度]

		if (g_goal.bBlendMotion == true)	// ブレンド有の場合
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
			// 現在のモーション情報
			fDiffKey = KeyNext.fRotZ - Key.fRotZ;
			fRotZCurrent = Key.fRotZ + (fDiffKey * fRateKey);
			// 角度補正
			fRotZCurrent = AngleCorrection(fRotZCurrent);
			// ブレンドモーション情報
			fDiffKeyBlend = KeyNextBlend.fRotZ - KeyBlend.fRotZ;
			fRotZBlend = KeyBlend.fRotZ + (fDiffKeyBlend * fRateKeyBlend);
			// 角度補正
			fRotZBlend = AngleCorrection(fRotZBlend);
			// 差分を求め、位置を求める
			fDiffBrend = fRotZBlend - fRotZCurrent;
			fRotZ = fRotZCurrent + (fDiffBrend * fRateBlend);

			// 角度補正
			fRotX = AngleCorrection(fRotX);
			fRotY = AngleCorrection(fRotY);
			fRotZ = AngleCorrection(fRotZ);
		}
		else // ブレンド無の場合
		{
			// 位置の更新 [Integer division by zero]に対処すること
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
			fDiffKey = AngleCorrection(fDiffKey);
			fRotX = Key.fRotX + fDiffKey * fRateKey;

			// Y
			fDiffKey = KeyNext.fRotY - Key.fRotY;
			fDiffKey = AngleCorrection(fDiffKey);
			fRotY = Key.fRotY + fDiffKey * fRateKey;

			// Z
			fDiffKey = KeyNext.fRotZ - Key.fRotZ;
			fDiffKey = AngleCorrection(fDiffKey);
			fRotZ = Key.fRotZ + fDiffKey * fRateKey;

			// 角度補正
			fRotX = AngleCorrection(fRotX);
			fRotY = AngleCorrection(fRotY);
			fRotZ = AngleCorrection(fRotZ);
		}

		// モデルの位置を更新
		g_goal.aModel[nCntModel].pos.x = fPosX + g_goal.aOffSet[nCntModel].x;
		g_goal.aModel[nCntModel].pos.y = fPosY + g_goal.aOffSet[nCntModel].y;
		g_goal.aModel[nCntModel].pos.z = fPosZ + g_goal.aOffSet[nCntModel].z;

		// モデルの角度を更新
		g_goal.aModel[nCntModel].rot.x = fRotX + g_goal.aOffSetRot[nCntModel].x;
		g_goal.aModel[nCntModel].rot.y = fRotY + g_goal.aOffSetRot[nCntModel].y;
		g_goal.aModel[nCntModel].rot.z = fRotZ + g_goal.aOffSetRot[nCntModel].z;

		// 角度補正
		g_goal.aModel[nCntModel].rot.x = AngleCorrection(g_goal.aModel[nCntModel].rot.x);
		g_goal.aModel[nCntModel].rot.y = AngleCorrection(g_goal.aModel[nCntModel].rot.y);
		g_goal.aModel[nCntModel].rot.z = AngleCorrection(g_goal.aModel[nCntModel].rot.z);

		if (g_goal.bDisp == true)
		{
			PrintDebugProc("%s%d%s : (%f, %f, %f)", "ゴールモデル[", nCntModel, "]の位置", g_goal.aModel[nCntModel].pos.x, g_goal.aModel[nCntModel].pos.y, g_goal.aModel[nCntModel].pos.z);
			PrintDebugProc("%s%d%s : (%f, %f, %f)", "ゴールモデル[", nCntModel, "]の角度", g_goal.aModel[nCntModel].rot.x, g_goal.aModel[nCntModel].rot.y, g_goal.aModel[nCntModel].rot.z);
		}
	}

	int time = GetNowTime();
	Player* pPlayer = GetPlayer();
	Camera* pCamera = GetCamera();
	if (g_goal.bDisp == true)
	{
		if (g_goal.bBlendMotion == true)
		{
			g_goal.nCounterMotionBlend++;	// ブレンドモーションカウンターを加算
			if (g_goal.nCounterMotionBlend >= g_goal.aMotionInfo[g_goal.motionTypeBlend].aKeyInfo[g_goal.nKeyBlend].nFrame)
			{
				g_goal.nKeyBlend++;
				g_goal.nCounterMotionBlend = RESET_DATA;
				g_goal.nKeyBlend = g_goal.nKeyBlend % g_goal.nNumKeyBlend;
			}

			g_goal.nCounterBlend++;	// ブレンドカウンターを加算
			if (g_goal.nCounterBlend >= g_goal.nFrameBlend)
			{
				g_goal.bBlendMotion = false;
				g_goal.bFinishMotion = false;
				g_goal.nCounterBlend = RESET_DATA;
				g_goal.motionType = g_goal.motionTypeBlend;
				g_goal.bLoopMotion = g_goal.aMotionInfo[g_goal.motionType].bLoop;
				g_goal.nNumKey = (int)g_goal.aMotionInfo[g_goal.motionType].nNumKey;
				g_goal.nKey = g_goal.nKeyBlend;
				g_goal.nCounterMotion = g_goal.nCounterMotionBlend;
			}
		}
		else
		{	// ブレンド無
			g_goal.nCounterMotion++;
			if (g_goal.nCounterMotion >= g_goal.aMotionInfo[g_goal.motionType].aKeyInfo[g_goal.nKey].nFrame)
			{
				g_goal.nCounterMotion = RESET_DATA;
				g_goal.nKey++;
				if (g_goal.bLoopMotion == false && g_goal.nKey + 1 >= g_goal.nNumKey)
				{
					g_goal.bDisp = false;
					AddScore(500000 + time * 100);
					ResetShadow(g_goal.nIdxShadow);
					SetParticle(PARTICLETYPE_EXPLOSION, g_goal.pos, COLOR_YELLOW, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_goal.pos, COLOR_YELLOW, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_goal.pos, COLOR_YELLOW, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_goal.pos, COLOR_RED, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_goal.pos, COLOR_GREEN, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_goal.pos, COLOR_CYAN, 10);
					g_goal.state = GOALSTATE_GOALAFTER;
					pPlayer->state = PLAYERSTATE_GOAL;
					pPlayer->nCounterState = 20;
					pPlayer->rotDest.y = pCamera->rot.y;
					PlaySound(SE_GROWUP);
					SetMotion(MOTIONTYPE_NEUTRAL, true, 5);
					pCamera->posVDest.y = 700.0f;		// カメラの視点を変更
					pCamera->posVDefault.y = 700.0f;
				}
				g_goal.nKey = g_goal.nKey % g_goal.nNumKey;
			}
		}
	}

	if (g_goal.bDisp == true)
	{
		PrintDebugProc("%s : %d", "モーションの種類", g_goal.motionType);
		PrintDebugProc("%s : %d", "現在のキー", g_goal.nKey);
		PrintDebugProc("%s : %d", "キーカウンター", g_goal.nCounterMotion);
		if (g_goal.bLoopMotion == true)
		{
			PrintDebugProc("%s : %s", "ループ状態", "true");
		}
		else
		{
			PrintDebugProc("%s : %s", "ループ状態", "false");
		}
		if (g_goal.bBlendMotion == true)
		{
			PrintDebugProc("%s : %s", "ブレンドモーション", "true");
			PrintDebugProc("%s : %d", "ブレンドモーションの種類", g_goal.motionTypeBlend);
			PrintDebugProc("%s : %d", "ブレンドカウンター", g_goal.nCounterBlend);
			PrintDebugProc("%s : %d", "処理するフレーム数", g_goal.nFrameBlend);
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
void SetGoalMotion(GOALMOTION_TYPE type, bool bBlendMotion, int nFrameBlend)
{
	g_goal.bBlendMotion = bBlendMotion;
	if (g_goal.bBlendMotion == true)
	{
		g_goal.motionTypeBlend = type;
		g_goal.nFrameBlend = nFrameBlend;
		g_goal.nNumKeyBlend = g_goal.aMotionInfo[g_goal.motionTypeBlend].nNumKey;
		g_goal.nKeyBlend = 0;

		g_goal.bLoopMotionBlend = g_goal.aMotionInfo[g_goal.motionTypeBlend].bLoop;
		g_goal.nCounterMotionBlend = RESET_DATA;
		g_goal.nCounterBlend = RESET_DATA;
	}
	else
	{
		g_goal.motionType = type;
		g_goal.nNumKey = g_goal.aMotionInfo[g_goal.motionType].nNumKey;
		g_goal.nKey = 0;
		g_goal.nCounterMotion = RESET_DATA;
		g_goal.bLoopMotion = g_goal.aMotionInfo[g_goal.motionType].bLoop;

		// 本体[0]の情報を設定
		g_goal.aModel[0].nIdxModelParent = -1;
		g_goal.aModel[0].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_goal.aOffSet[0] = g_goal.aModel[0].pos;
		g_goal.aModel[0].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_goal.aOffSetRot[0] = g_goal.aModel[0].rot;
		// 留め具[1]の情報を設定
		g_goal.aModel[1].nIdxModelParent = 0;
		g_goal.aModel[1].pos = D3DXVECTOR3(-8.0f, 0.0f, 0.0f);
		g_goal.aOffSet[1] = g_goal.aModel[1].pos;
		g_goal.aModel[1].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_goal.aOffSetRot[1] = g_goal.aModel[1].rot;
	}
}

//======================================================================================
// モーションの設定
//======================================================================================
void SetGoal(D3DXVECTOR3 pos)
{
	if (g_goal.bDisp == false)
	{
		g_goal.pos = pos;
		g_goal.bDisp = true;
		// 影のIDを設定
		g_goal.nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 17.0f, 10.0f);
	}
}
