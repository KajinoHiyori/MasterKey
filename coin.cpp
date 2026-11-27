//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[coin.cpp]
//
//======================================================================================
#include "main.h"
#include "coin.h"
#include "player.h"
#include "score.h"
#include "meshfield.h"
#include "particle.h"
#include "block.h"
#include "decoration.h"
#include "shadow.h"
#include "goal.h"
#include "color.h"
#include "sound.h"
#include "input.h"

// マクロ定義
#define NUM_COIN		(COINTYPE_MAX)	// モデルの数
#define SHADOW			(7.0f)			// 影の大きさ
#define BLANK			(0.001f)		// 空白
#define PARTICLE		(10)			// パーティクルの寿命
#define INERTIA			(0.1f)			// 慣性
#define GRAVITY			(0.75f)			// 重力
#define FIELD_W			(300)			// 自動配置の幅
#define FIELD_D			(300)			// 自動配置の幅
#define HEIGHT			(600.0f)		// 自動配置の高度
#define FALL			(20)			// 自動配置間隔
#define POINT			(1000)			// コインのポイント
#define ANGLE_DOUBLE	(629)			// 角度の最大数(*2)
#define MAX_ANGLE		(314)			// 角度の最大数
#define ANGLE_ADJUST	(100.0f)		// 角度の値を指定
#define BIGCOIN			(1)				// 大きいコインが落ちてくる条件
#define RAND_BIGCOIN	(rand() % 25)	// 大きいコインが落ちてくる確率を管理
#define RAND_LEFT		((float)((rand() % FIELD_W) - FIELD_W - FIELD_W / 2))	// ランダム配置左
#define RAND_CENTER		((float)((rand() % FIELD_W) - FIELD_W + FIELD_W / 2))	// ランダム配置中央
#define RAND_RIGHT		((float)((rand() % FIELD_W) + FIELD_W / 2))				// ランダム配置右
#define RAND_BACK		((float)((rand() % FIELD_D) + FIELD_D / 2))				// ランダム配置奥
#define RAND_MIDDLE		((float)((rand() % FIELD_D) - FIELD_D / 2))				// ランダム配置中心
#define RAND_FRONT		((float)((rand() % FIELD_D) - FIELD_D - FIELD_D / 2))	// ランダム配置手前
#define RAND_COLOR		((float)(rand() % COL_MAX) / COL_MAX)					// 配色のランダム

#define DEFALT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN			(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// コインの大きさの初期化値(最小)
#define VTX_MAX			(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// コインの大きさの初期化値(最大)

// モデルの読み込み
const char* c_apFilenameCoin[NUM_COIN] =
{
	"data\\MODEL\\coin\\highcoin.x",	// コイン
	"data\\MODEL\\coin\\highcoins.x",	// コイン
	"data\\MODEL\\coin\\coin_000.x",	// コイン
	"data\\MODEL\\coin\\coin_001.x",	// コイン
};

// グローバル変数
CoinModel g_aCoinModel[NUM_COIN];		// モデルの種類を管理
Coin g_aCoin[MAX_COIN];		// コインの情報を格納
int g_nCounterRain;			// コインの落下間隔を管理
bool g_bAllCoins;			// フィールド上のコイン獲得状態を管理[trueで全取得]

//======================================================================================
// コインの初期化処理
//======================================================================================
void InitCoin(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ
	BYTE* pVtxBuff;				// 頂点バッファへのポインタ
	D3DXVECTOR3 vtxMin = VTX_MIN;	// コインの大きさをローカルで保存
	D3DXVECTOR3 vtxMax = VTX_MAX;	// コインの大きさをローカルで保存
	g_nCounterRain = RESET_DATA;	// コインの落下間隔をリセット
	g_bAllCoins = false;			// コインをすべて獲得していない状態にする

	// モデル情報の初期化
	for (int nCntModel = RESET_DATA; nCntModel < NUM_COIN; nCntModel++)
	{
		g_aCoinModel[nCntModel].pMesh		= NULL;
		g_aCoinModel[nCntModel].pBuffMat	= NULL;
		g_aCoinModel[nCntModel].dwNumMat	= RESET_DATA;
		g_aCoinModel[nCntModel].vtxMax		= VTX_MAX;
		g_aCoinModel[nCntModel].vtxMin		= VTX_MIN;
	}

	// Coin情報の初期化
	for (int nCntCoin = RESET_DATA; nCntCoin < MAX_COIN; nCntCoin++)
	{
		g_aCoin[nCntCoin].pos			= DEFALT;
		g_aCoin[nCntCoin].posOld		= DEFALT;
		g_aCoin[nCntCoin].rot			= DEFALT;
		g_aCoin[nCntCoin].move			= DEFALT;
		g_aCoin[nCntCoin].type			= COINTYPE_ONE;
		g_aCoin[nCntCoin].nIdxShadow	= -1;
		g_aCoin[nCntCoin].bUse			= false;
	}

	// Xファイルの読み込み
	for (int nCntModel = RESET_DATA; nCntModel < NUM_COIN; nCntModel++)
	{
		D3DXLoadMeshFromX(c_apFilenameCoin[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_aCoinModel[nCntModel].pBuffMat, NULL, &g_aCoinModel[nCntModel].dwNumMat, &g_aCoinModel[nCntModel].pMesh);

		// 頂点数を取得
		nNumVtx = g_aCoinModel[nCntModel].pMesh->GetNumVertices();

		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_aCoinModel[nCntModel].pMesh->GetFVF());

		// 頂点バッファをロック
		g_aCoinModel[nCntModel].pMesh->LockVertexBuffer(D3DLOCK_READONLY, (void**)&pVtxBuff);

		// コインの大きさを取得
		for (int nCntVtx = RESET_DATA; nCntVtx < nNumVtx; nCntVtx++, pVtxBuff += dwSizeFVF)
		{
			D3DXVECTOR3 vtx = *(D3DXVECTOR3*)pVtxBuff;	// 頂点座標の代入
			// X座標の比較
			if (vtxMin.x >= vtx.x)			// 保存されている最小のX座標より小さい場合
			{
				vtxMin.x = vtx.x;
			}
			else if (vtxMax.x <= vtx.x)	// 保存されている最大のX座標より大きい場合
			{
				vtxMax.x = vtx.x;
			}

			// Y座標の比較
			if (vtxMin.y >= vtx.y)			// 保存されている最小のY座標より小さい場合
			{
				vtxMin.y = vtx.y;
			}
			else if (vtxMax.y <= vtx.y)	// 保存されている最大のY座標より大きい場合
			{
				vtxMax.y = vtx.y;
			}

			// Z座標の比較
			if (vtxMin.z >= vtx.z)			// 保存されている最小のZ座標より小さい場合
			{
				vtxMin.z = vtx.z;
			}
			else if (vtxMax.z <= vtx.z)	// 保存されている最大のZ座標より大きい場合
			{
				vtxMax.z = vtx.z;
			}
		}

		// 頂点バッファをアンロック
		g_aCoinModel[nCntModel].pMesh->UnlockVertexBuffer();

		// コインの当たり判定を各配列に代入
		g_aCoinModel[nCntModel].vtxMin = vtxMin;
		g_aCoinModel[nCntModel].vtxMax = vtxMax;

		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_aCoinModel[nCntModel].pBuffMat->GetBufferPointer();

		// テクスチャの読み込み
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aCoinModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_aCoinModel[nCntModel].apTexture[nCntMat]);
			}
		}
	}
}

//======================================================================================
// コインの終了処理
//======================================================================================
void UninitCoin(void)
{
	// メッシュの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_COIN; nCntModel++)
	{
		if (g_aCoinModel[nCntModel].pMesh != NULL)
		{
			g_aCoinModel[nCntModel].pMesh->Release();
			g_aCoinModel[nCntModel].pMesh = NULL;
		}
	}

	// テクスチャの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_COIN; nCntModel++)
	{
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aCoinModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_aCoinModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_aCoinModel[nCntModel].apTexture[nCntMat]->Release();
				g_aCoinModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}
	}

	// マテリアルの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_COIN; nCntModel++)
	{
		if (g_aCoinModel[nCntModel].pBuffMat != NULL)
		{
			g_aCoinModel[nCntModel].pBuffMat->Release();
			g_aCoinModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// コインの更新処理
//======================================================================================
void UpdateCoin(void)
{
	MeshField* pMeshField = GetMeshField();
	Goal* pGoal = GetGoal();
	MODE mode = GetMode();
	int nCounterCoin = RESET_DATA;		// フィールド上のコイン数を獲得
	bool bAllCoinsOld = g_bAllCoins;	// 過去のコイン獲得状態を保存

	for (int nCntCoin = RESET_DATA; nCntCoin < MAX_COIN; nCntCoin++)
	{
		if (g_aCoin[nCntCoin].bUse == true)
		{
			g_aCoin[nCntCoin].posOld = g_aCoin[nCntCoin].pos;	// 過去の位置を保存

			// 高度限界
			if (g_aCoin[nCntCoin].pos.y < pMeshField->pos.y)
			{
				g_aCoin[nCntCoin].pos.y = pMeshField->pos.y;
				g_aCoin[nCntCoin].move.y = RESET_DATA;
			}

			// ブロックとの当たり判定
			if (CollisionBlock(&g_aCoin[nCntCoin].pos, &g_aCoin[nCntCoin].posOld, &g_aCoin[nCntCoin].move, g_aCoinModel[g_aCoin[nCntCoin].type].vtxMin, g_aCoinModel[g_aCoin[nCntCoin].type].vtxMax) == true)
			{
				
			}

			// 飾りとの当たり判定
			if (CollisionDecoration(&g_aCoin[nCntCoin].pos, &g_aCoin[nCntCoin].posOld, &g_aCoin[nCntCoin].move, g_aCoinModel[g_aCoin[nCntCoin].type].vtxMin, g_aCoinModel[g_aCoin[nCntCoin].type].vtxMax) == true)
			{

			}

			g_aCoin[nCntCoin].move.y -= GRAVITY;
			g_aCoin[nCntCoin].pos += g_aCoin[nCntCoin].move;

			g_aCoin[nCntCoin].move.y += (0.0f - g_aCoin[nCntCoin].move.y) * INERTIA;

			// オブジェクトとの距離を指定
			float fHeight = DistanceShadow(&g_aCoin[nCntCoin].pos, g_aCoinModel[g_aCoin[nCntCoin].type].vtxMin, g_aCoinModel[g_aCoin[nCntCoin].type].vtxMax);
			
			// 影の色を指定
			SetShadowColorData(g_aCoin[nCntCoin].nIdxShadow, g_aCoin[nCntCoin].pos.y, fHeight);
			
			// 影の位置を更新
			SetPositionShadow(g_aCoin[nCntCoin].nIdxShadow, D3DXVECTOR3(g_aCoin[nCntCoin].pos.x, fHeight, g_aCoin[nCntCoin].pos.z));
		
			// コインを回転させる
			switch (g_aCoin[nCntCoin].type)
			{
			case COINTYPE_ONE:	// コイン1枚
				g_aCoin[nCntCoin].rot.y -= 0.07f;
				break;

			case COINTYPE_27:	// コイン27枚
				SetParticle(PARTICLETYPE_COINS, D3DXVECTOR3(g_aCoin[nCntCoin].pos.x, g_aCoin[nCntCoin].pos.y + 10.0f, g_aCoin[nCntCoin].pos.z), COLOR_RED_ALPHA, 1);
				g_aCoin[nCntCoin].rot.y -= 0.005f;
				break;

			case COINTYPE_LOW:	// コイン1枚
				g_aCoin[nCntCoin].rot.y -= 0.07f;
				break;

			case COINTYPE_LOW27:	// コイン27枚
				SetParticle(PARTICLETYPE_COINS, D3DXVECTOR3(g_aCoin[nCntCoin].pos.x, g_aCoin[nCntCoin].pos.y + 10.0f, g_aCoin[nCntCoin].pos.z), COLOR_YELLOW_ALPHA, 1);
				g_aCoin[nCntCoin].rot.y -= 0.005f;
				break;
			}

			nCounterCoin++;
		}
	}

	// コインが全て取得された場合スコアを加算
	if (nCounterCoin == RESET_DATA && bAllCoinsOld == false)
	{
		g_bAllCoins = true;
		AddScore(1000000);
	}

	// 条件クリアでコインラッシュ
	if ((pGoal->state == GOALSTATE_END || g_bAllCoins == true) && mode == MODE_GAME)
	//if (mode == MODE_GAME)
	{
		CoinRain();
	}
}

//======================================================================================
// コインの描画処理
//======================================================================================
void DrawCoin(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ

	for (int nCntCoin = RESET_DATA; nCntCoin < MAX_COIN; nCntCoin++)
	{
		if (g_aCoin[nCntCoin].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aCoin[nCntCoin].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aCoin[nCntCoin].rot.y, g_aCoin[nCntCoin].rot.x, g_aCoin[nCntCoin].rot.z);
			D3DXMatrixMultiply(&g_aCoin[nCntCoin].mtxWorld, &g_aCoin[nCntCoin].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aCoin[nCntCoin].pos.x, g_aCoin[nCntCoin].pos.y, g_aCoin[nCntCoin].pos.z);
			D3DXMatrixMultiply(&g_aCoin[nCntCoin].mtxWorld, &g_aCoin[nCntCoin].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aCoin[nCntCoin].mtxWorld);

			// 現在のマテリアルを取得
			pDevice->GetMaterial(&matDef);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_aCoinModel[g_aCoin[nCntCoin].type].pBuffMat->GetBufferPointer();

			// マテリアルごとにコインを描画
			for (int nCntMat = RESET_DATA; nCntMat < (int)g_aCoinModel[g_aCoin[nCntCoin].type].dwNumMat; nCntMat++)
			{
				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				pDevice->SetTexture(0, g_aCoinModel[g_aCoin[nCntCoin].type].apTexture[nCntMat]);

				// コインパーツの描画
				g_aCoinModel[g_aCoin[nCntCoin].type].pMesh->DrawSubset(nCntMat);
			}

			// 保存していたマテリアルに戻す
			pDevice->SetMaterial(&matDef);
		}
	}
}

//======================================================================================
// コインの雨を降らせる
//======================================================================================
void CoinRain(void)
{
	if (g_nCounterRain % FALL == RESET_DATA)
	{
		// 左奥にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_LEFT, HEIGHT, RAND_BACK), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_LEFT, HEIGHT, RAND_BACK), DEFALT, COINTYPE_LOW);
		}
		// 中央奥にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_CENTER, HEIGHT, RAND_BACK), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_CENTER, HEIGHT, RAND_BACK), DEFALT, COINTYPE_LOW);
		}
		// 右奥にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_RIGHT, HEIGHT, RAND_BACK), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_RIGHT, HEIGHT, RAND_BACK), DEFALT, COINTYPE_LOW);
		}
		// 左中心にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_LEFT, HEIGHT, RAND_MIDDLE), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_LEFT, HEIGHT, RAND_MIDDLE), DEFALT, COINTYPE_LOW);
		}
		// 右中心にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_RIGHT, HEIGHT, RAND_MIDDLE), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_RIGHT, HEIGHT, RAND_MIDDLE), DEFALT, COINTYPE_LOW);
		}

		// 左手前にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_LEFT, HEIGHT, RAND_FRONT), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_LEFT, HEIGHT, RAND_FRONT), DEFALT, COINTYPE_LOW);
		}
		// 中央手前にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_CENTER, HEIGHT, RAND_FRONT), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_CENTER, HEIGHT, RAND_FRONT), DEFALT, COINTYPE_LOW);
		}
		// 右手前にコインを降らせる
		if (RAND_BIGCOIN < BIGCOIN)
		{
			PlaySound(SE_FALLCOIN);
			SetCoin(D3DXVECTOR3(RAND_RIGHT, HEIGHT, RAND_FRONT), DEFALT, COINTYPE_LOW27);
		}
		else
		{
			SetCoin(D3DXVECTOR3(RAND_RIGHT, HEIGHT, RAND_FRONT), DEFALT, COINTYPE_LOW);
		}
	}
	g_nCounterRain++;
}

//======================================================================================
// コインを配置
//======================================================================================
void SetCoin(D3DXVECTOR3 pos, D3DXVECTOR3 rot, COINTYPE type)
{
	for (int nCntCoin = RESET_DATA; nCntCoin < MAX_COIN; nCntCoin++)
	{
		if (g_aCoin[nCntCoin].bUse == false)
		{
			g_aCoin[nCntCoin].pos = pos;
			g_aCoin[nCntCoin].rot = rot;
			g_aCoin[nCntCoin].rot.y = (float)((rand() % ANGLE_DOUBLE - MAX_ANGLE) / ANGLE_ADJUST);	// 回転角度をランダムで開始
			g_aCoin[nCntCoin].type = type;
			g_aCoin[nCntCoin].bUse = true;
			
			// 影のIDを設定
			switch (g_aCoin[nCntCoin].type)
			{
			case COINTYPE_ONE:	// 一枚のコインの場合
				g_aCoin[nCntCoin].nIdxShadow = SetShadow(SHADOWTYPE_CIRCLE, 5.0f, 5.0f);
				break;

			case COINTYPE_27:	// 複数枚の場合
				g_aCoin[nCntCoin].nIdxShadow = SetShadow(SHADOWTYPE_CIRCLE, 35.0f, 35.0f);
				break;

			case COINTYPE_LOW:	// 一枚のコインの場合
				g_aCoin[nCntCoin].nIdxShadow = SetShadow(SHADOWTYPE_CIRCLE, 5.0f, 5.0f);
				break;

			case COINTYPE_LOW27:	// 複数枚の場合
				g_aCoin[nCntCoin].nIdxShadow = SetShadow(SHADOWTYPE_CIRCLE, 35.0f, 35.0f);
				break;
			}
			break;
		}
	}
}

//======================================================================================
// コインとの当たり判定
//======================================================================================
void CollisionCoin(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax)
{
	for (int nCntCoin = RESET_DATA; nCntCoin < MAX_COIN; nCntCoin++)
	{
		if (g_aCoin[nCntCoin].bUse == true)
		{
			// コインの高度の範囲に収まっているとき、XZ方向の当たり判定を行う
			if (pPos->y + vtxMax.y >= g_aCoin[nCntCoin].pos.y + g_aCoinModel[g_aCoin[nCntCoin].type].vtxMin.y &&	// コインの下端より大きい
				pPos->y + vtxMin.y <= g_aCoin[nCntCoin].pos.y + g_aCoinModel[g_aCoin[nCntCoin].type].vtxMax.y &&	// コインの上端より小さい
				pPos->x + vtxMax.x >= g_aCoin[nCntCoin].pos.x + g_aCoinModel[g_aCoin[nCntCoin].type].vtxMin.x &&	// ブロックの左端より右にいる
				pPos->x + vtxMin.x <= g_aCoin[nCntCoin].pos.x + g_aCoinModel[g_aCoin[nCntCoin].type].vtxMax.x &&	// ブロックの右端より左にいる
				pPos->z + vtxMax.z >= g_aCoin[nCntCoin].pos.z + g_aCoinModel[g_aCoin[nCntCoin].type].vtxMin.z &&	// ブロックの手前より奥にいる
				pPos->z + vtxMin.z <= g_aCoin[nCntCoin].pos.z + g_aCoinModel[g_aCoin[nCntCoin].type].vtxMax.z)		// ブロックの奥より手前にいる
			{
				PlaySound(SE_COIN);
				g_aCoin[nCntCoin].bUse = false;
				ResetShadow(g_aCoin[nCntCoin].nIdxShadow);
				switch (g_aCoin[nCntCoin].type)
				{
				case COINTYPE_ONE:
					AddScore(POINT);
					SetVibration(10000, 10000, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_aCoin[nCntCoin].pos, COLOR_RED, PARTICLE);
					break;

				case COINTYPE_27:
					AddScore(POINT * 27);
					SetVibration(30000, 30000, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_aCoin[nCntCoin].pos, COLOR_RED, PARTICLE);
					SetParticle(PARTICLETYPE_EXPLOSION, g_aCoin[nCntCoin].pos, COLOR_RED, PARTICLE);
					break;

				case COINTYPE_LOW:
					AddScore((int)(POINT * 0.25f));
					SetVibration(10000, 10000, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_aCoin[nCntCoin].pos, COLOR_YELLOW, PARTICLE);
					break;

				case COINTYPE_LOW27:
					AddScore((int)(POINT * 0.25f * 27));
					SetVibration(30000, 30000, 10);
					SetParticle(PARTICLETYPE_EXPLOSION, g_aCoin[nCntCoin].pos, COLOR_YELLOW, PARTICLE);
					SetParticle(PARTICLETYPE_EXPLOSION, g_aCoin[nCntCoin].pos, COLOR_YELLOW, PARTICLE);
					break;
				}
			}
		}
	}
}

//======================================================================================
// コインの情報を渡す
//======================================================================================
Coin* GetCoin(void)
{
	return &g_aCoin[RESET_DATA];
}