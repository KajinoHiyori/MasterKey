//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[block.cpp]
//
//======================================================================================
#include "main.h"
#include "block.h"
#include "player.h"
#include "meshring.h"
#include "meshfield.h"
#include "particle.h"
#include "shadow.h"
#include "color.h"
#include "goal.h"

// マクロ定義
#define NUM_BLOCK	(BLOCKTYPE_MAX)	// モデルの数
#define BLANK		(0.001f)		// 空白
#define DEFALT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN		(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// ブロックの大きさの初期化値(最小)
#define VTX_MAX		(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// ブロックの大きさの初期化値(最大)

// テクスチャの読み込み
const char* c_apFilenameBlock[NUM_BLOCK] =
{
	"data\\MODEL\\block\\block_000.x",	// ブロック[0]
	"data\\MODEL\\block\\block_001.x",	// ブロック[0]
	"data\\MODEL\\block\\block_002.x",	// ブロック[0]
	"data\\MODEL\\block\\block_003.x",	// ブロック[10]
	"data\\MODEL\\block\\block_004.x",	// ブロック[11]
	"data\\MODEL\\block\\block_005.x",	// ブロック[12]
	"data\\MODEL\\block\\block_006.x",	// ブロック[13]
	"data\\MODEL\\block\\block_007.x"		// ブロック[14]
};

// グローバル変数
BlockModel g_aBlockModel[NUM_BLOCK];		// モデルの種類を管理
Block g_aBlock[MAX_BLOCK];		// ブロックの情報を格納

//======================================================================================
// ブロックの初期化処理
//======================================================================================
void InitBlock(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ
	BYTE* pVtxBuff;				// 頂点バッファへのポインタ

	// モデル情報の初期化
	for (int nCntModel = RESET_DATA; nCntModel < NUM_BLOCK; nCntModel++)
	{
		g_aBlockModel[nCntModel].pMesh = NULL;
		g_aBlockModel[nCntModel].pBuffMat = NULL;
		g_aBlockModel[nCntModel].dwNumMat = RESET_DATA;
		g_aBlockModel[nCntModel].vtxMax = VTX_MAX;
		g_aBlockModel[nCntModel].vtxMin = VTX_MIN;
	}

	// Xファイルの読み込み
	for (int nCntModel = RESET_DATA; nCntModel < NUM_BLOCK; nCntModel++)
	{
		D3DXVECTOR3 vtxMin = VTX_MIN;	// ブロックの大きさをローカルで保存
		D3DXVECTOR3 vtxMax = VTX_MAX;	// ブロックの大きさをローカルで保存

		D3DXLoadMeshFromX(c_apFilenameBlock[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_aBlockModel[nCntModel].pBuffMat, NULL, &g_aBlockModel[nCntModel].dwNumMat, &g_aBlockModel[nCntModel].pMesh);

		// 頂点数を取得
		nNumVtx = g_aBlockModel[nCntModel].pMesh->GetNumVertices();

		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_aBlockModel[nCntModel].pMesh->GetFVF());

		// 頂点バッファをロック
		g_aBlockModel[nCntModel].pMesh->LockVertexBuffer(D3DLOCK_READONLY, (void**)&pVtxBuff);

		// ブロックの大きさを取得
		for (int nCntVtx = RESET_DATA; nCntVtx < nNumVtx; nCntVtx++, pVtxBuff += dwSizeFVF)
		{
			D3DXVECTOR3 vtx = *(D3DXVECTOR3*)pVtxBuff;	// 頂点座標の代入
			// X座標の比較
			if (vtxMin.x >= vtx.x)		// 保存されている最小のX座標より小さい場合
			{
				vtxMin.x = vtx.x;
			}
			else if (vtxMax.x <= vtx.x)	// 保存されている最大のX座標より大きい場合
			{
				vtxMax.x = vtx.x;
			}

			// Y座標の比較
			if (vtxMin.y >= vtx.y)		// 保存されている最小のY座標より小さい場合
			{
				vtxMin.y = vtx.y;
			}
			else if (vtxMax.y <= vtx.y)	// 保存されている最大のY座標より大きい場合
			{
				vtxMax.y = vtx.y;
			}

			// Z座標の比較
			if (vtxMin.z >= vtx.z)		// 保存されている最小のZ座標より小さい場合
			{
				vtxMin.z = vtx.z;
			}
			else if (vtxMax.z <= vtx.z)	// 保存されている最大のZ座標より大きい場合
			{
				vtxMax.z = vtx.z;
			}
		}

		// 頂点バッファをアンロック
		g_aBlockModel[nCntModel].pMesh->UnlockVertexBuffer();

		// ブロックの当たり判定を各配列に代入
		g_aBlockModel[nCntModel].vtxMin = vtxMin;
		g_aBlockModel[nCntModel].vtxMax = vtxMax;

		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_aBlockModel[nCntModel].pBuffMat->GetBufferPointer();

		// テクスチャの読み込み
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aBlockModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_aBlockModel[nCntModel].apTexture[nCntMat]);
			}
		}
	}

	// Block情報の初期化
	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		g_aBlock[nCntBlock].pos = DEFALT;
		g_aBlock[nCntBlock].rot = DEFALT;
		g_aBlock[nCntBlock].type = BLOCKTYPE_BOOK000;
		g_aBlock[nCntBlock].nIdxShadow = -1;
		g_aBlock[nCntBlock].fSize = g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x;
		g_aBlock[nCntBlock].bUse = false;
	}
}

//======================================================================================
// ブロックの終了処理
//======================================================================================
void UninitBlock(void)
{
	// メッシュの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_BLOCK; nCntModel++)
	{
		if (g_aBlockModel[nCntModel].pMesh != NULL)
		{
			g_aBlockModel[nCntModel].pMesh->Release();
			g_aBlockModel[nCntModel].pMesh = NULL;
		}
	}

	// テクスチャの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_BLOCK; nCntModel++)
	{
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aBlockModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_aBlockModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_aBlockModel[nCntModel].apTexture[nCntMat]->Release();
				g_aBlockModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}
	}

	// マテリアルの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_BLOCK; nCntModel++)
	{
		if (g_aBlockModel[nCntModel].pBuffMat != NULL)
		{
			g_aBlockModel[nCntModel].pBuffMat->Release();
			g_aBlockModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// ブロックの更新処理
//======================================================================================
void UpdateBlock(void)
{
	MeshField* pMeshField = GetMeshField();
	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		if (g_aBlock[nCntBlock].bUse == true)
		{
			// オブジェクトとの距離を指定
			float fHeight = DistanceShadow(&g_aBlock[nCntBlock].pos, g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin, g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax);
			
			// 影の色を指定
			SetShadowColorData(g_aBlock[nCntBlock].nIdxShadow, g_aBlock[nCntBlock].pos.y, fHeight);

			// 影の位置を更新
			SetPositionShadow(g_aBlock[nCntBlock].nIdxShadow, D3DXVECTOR3(g_aBlock[nCntBlock].pos.x, fHeight, g_aBlock[nCntBlock].pos.z));
		}
	}
}

//======================================================================================
// ブロックの描画処理
//======================================================================================
void DrawBlock(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ
	Player* pPlayer = GetPlayer();
	MODE mode = GetMode();
	Goal* pGoal = GetGoal();

	// マテリアルの色を保存
	float fRed = 0.0f;
	float fGreen = 0.0f;
	float fBlue = 0.0f;

	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		if (g_aBlock[nCntBlock].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aBlock[nCntBlock].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aBlock[nCntBlock].rot.y, g_aBlock[nCntBlock].rot.x, g_aBlock[nCntBlock].rot.z);
			D3DXMatrixMultiply(&g_aBlock[nCntBlock].mtxWorld, &g_aBlock[nCntBlock].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aBlock[nCntBlock].pos.x, g_aBlock[nCntBlock].pos.y, g_aBlock[nCntBlock].pos.z);
			D3DXMatrixMultiply(&g_aBlock[nCntBlock].mtxWorld, &g_aBlock[nCntBlock].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aBlock[nCntBlock].mtxWorld);

			// 現在のマテリアルを取得
			pDevice->GetMaterial(&matDef);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_aBlockModel[g_aBlock[nCntBlock].type].pBuffMat->GetBufferPointer();

			for (int nCntMat = RESET_DATA; nCntMat < (int)g_aBlockModel[g_aBlock[nCntBlock].type].dwNumMat; nCntMat++)
			{
				// 現在のマテリアルの色を保存
				fRed = pMat[nCntMat].MatD3D.Diffuse.r;
				fGreen = pMat[nCntMat].MatD3D.Diffuse.g;
				fBlue = pMat[nCntMat].MatD3D.Diffuse.b;

				if (mode == MODE_GAME && pGoal->state == GOALSTATE_END)
				{
					pMat[nCntMat].MatD3D.Diffuse.r = 0.7f;
					pMat[nCntMat].MatD3D.Diffuse.g = 0.7f;
					pMat[nCntMat].MatD3D.Diffuse.b = 0.7f;
				}

				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				if (mode == MODE_GAME && pGoal->state == GOALSTATE_END)
				{
					pDevice->SetTexture(0, NULL);
				}
				else
				{
					pDevice->SetTexture(0, g_aBlockModel[g_aBlock[nCntBlock].type].apTexture[nCntMat]);
				}

				// ブロックパーツの描画
				g_aBlockModel[g_aBlock[nCntBlock].type].pMesh->DrawSubset(nCntMat);	// ここでモデルの形を指定しているため、g_aBlockModelの中身を設定する必要がある
			
				// 元のマテリアルの色に戻す
				pMat[nCntMat].MatD3D.Diffuse.r = fRed;
				pMat[nCntMat].MatD3D.Diffuse.g = fGreen;
				pMat[nCntMat].MatD3D.Diffuse.b = fBlue;
			}

			// 保存していたマテリアルに戻す
			pDevice->SetMaterial(&matDef);
		}
	}
}

//======================================================================================
// ブロックを配置
//======================================================================================
void SetBlock(D3DXVECTOR3 pos, D3DXVECTOR3 rot, BLOCKTYPE type)
{
	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		if (g_aBlock[nCntBlock].bUse == false)
		{
			g_aBlock[nCntBlock].pos = pos;
			g_aBlock[nCntBlock].rot = rot;
			g_aBlock[nCntBlock].type = type;
			g_aBlock[nCntBlock].bUse = true;

			// 影のIDを設定
			switch (g_aBlock[nCntBlock].type)
			{
			case BLOCKTYPE_BOOK000:	// 本
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 180.0f, 180.0f);
				break;

			case BLOCKTYPE_WALLBLACK0:	// 黒鉛筆[正面]
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 40.0f, 10.0f);
				break;

			case BLOCKTYPE_WALLBLACK1:	// 黒鉛筆[左右]
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 10.0f, 40.0f);
				break;

			case BLOCKTYPE_TOYORANGE:	// 橙ブロック
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 20.0f, 30.0f);
				break;

			case BLOCKTYPE_TOYBLUE:		// 青ブロック
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 40.0f, 20.0f);
				break;

			case BLOCKTYPE_TOYYELLOW:	// 黄ブロック
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 20.0f, 20.0f);
				break;

			case BLOCKTYPE_STICKYNOTE:	// 付箋
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 30.0f, 30.0f);
				break;

			case BLOCKTYPE_GOAL:		// ゴールブロック
				g_aBlock[nCntBlock].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 40.0f, 20.0f);
				break;
			}
		
			break;
		}
	}
}

//======================================================================================
// ブロックの情報を渡す
//======================================================================================
Block* GetBlock(void)
{
	return &g_aBlock[RESET_DATA];
}

//======================================================================================
// ブロックのモデル情報を渡す
//======================================================================================
BlockModel* GetBlockModel(void)
{
	return &g_aBlockModel[RESET_DATA];
}

//======================================================================================
// ブロックとの当たり判定
//======================================================================================
bool CollisionBlock(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax)
{
	Player* pPlayer = GetPlayer();
	float posX = pPlayer->pos.x;
	float posY = pPlayer->pos.y;
	float posZ = pPlayer->pos.z;
	bool bLand = false;

	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		if (g_aBlock[nCntBlock].bUse == true)
		{
			// ブロックの高度の範囲に収まっているとき、XZ方向の当たり判定を行う
			if (pPos->y + vtxMax.y > g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.y &&	// ブロックの下端より大きい
				pPos->y + vtxMin.y < g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.y)	// ブロックの上端より小さい
			{
				// X方向の当たり判定
				if (pPos->z + vtxMax.z > g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.z &&	// ブロックの手前より奥にいる
					pPos->z + vtxMin.z < g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.z)	// ブロックの奥より手前にいる
				{
					if (pPosOld->x + vtxMax.x < g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.x &&	// 前回の位置がブロックの左側より左にある &&
						pPos->x + vtxMax.x > g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.x)		// 今回の位置がブロックの左端より右にいる(めり込んでいる)
					{
						pPos->x = g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.x - vtxMax.x - BLANK;
						pMove->x = RESET_DATA;
					}
					if (pPosOld->x + vtxMin.x > g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x &&	// 前回の位置がブロックの左側より左にある &&
						pPos->x + vtxMin.x < g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x)		// 今回の位置がブロックの左端より右にいる(めり込んでいる)
					{
						pPos->x = g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x - vtxMin.x + BLANK;
						pMove->x = RESET_DATA;
					}
				}

				// Z方向の当たり判定
				if (pPos->x + vtxMax.x > g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.x &&	// ブロックの左端より右にいる
					pPos->x + vtxMin.x < g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x)	// ブロックの右端より左にいる
				{
					if (pPosOld->z + vtxMax.x <= g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.z &&	// 前回の位置がブロックの手前より前にある &&
						pPos->z + vtxMax.x >= g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.z)		// 今回の位置がブロックの手前より奥にいる(めり込んでいる)
					{
						pPos->z = g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.z - vtxMax.z;
						pMove->z = RESET_DATA;
					}
					if (pPosOld->z + vtxMin.z >= g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.z &&	// 前回の位置がブロックの奥より奥にある &&
						pPos->z + vtxMin.z <= g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.z)		// 今回の位置がブロックの奥より手前にいる(めり込んでいる)
					{
						pPos->z = g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.z - vtxMin.z;
						pMove->z = RESET_DATA;
					}
				}
			}

			if (pPos->x + vtxMax.x > g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.x &&	// ブロックの左端より右にいる
				pPos->x + vtxMin.x < g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x &&	// ブロックの右端より左にいる
				pPos->z + vtxMax.z > g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.z &&	// ブロックの手前より奥にいる
				pPos->z + vtxMin.z < g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.z)	// ブロックの奥より手前にいる
			{
				if (pPosOld->y + vtxMax.y > g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.y &&	// 前回の位置がブロックの上端より上にある
					pPos->y + vtxMin.y < g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.y)		// 今回の位置がブロックの上端より下にある
				{
					pPos->y = g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.y - vtxMin.y;
					pMove->y = RESET_DATA;
					bLand = true;
				}
				if (pPosOld->y + vtxMax.y < g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.y &&	// 前回の位置がブロックの下端より下にある
					pPos->y + vtxMax.y > g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.y)		// 今回の位置がブロックの下端より上にある
				{
					pPos->y = g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.y - vtxMax.y;
					pMove->y = RESET_DATA;
				}
			}
		}
	}
	return bLand;
}

//======================================================================================
// ブロックとオブジェクトの距離
//======================================================================================
float DistanceShadow(D3DXVECTOR3* pPos, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax)
{
	float fDistanceY = 0.0f;
	MeshField* pMeshField = GetMeshField();
	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_BLOCK; nCntBlock++)
	{
		if (g_aBlock[nCntBlock].bUse == true)
		{
			if (pPos->x >= g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.x &&	// ブロックの左端より右にいる
				pPos->x <= g_aBlock[nCntBlock].pos.x + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.x &&	// ブロックの右端より左にいる
				pPos->z >= g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMin.z &&	// ブロックの手前より奥にいる
				pPos->z <= g_aBlock[nCntBlock].pos.z + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.z)		// ブロックの奥より手前にいる
			{
				if (pPos->y >= g_aBlock[nCntBlock].pos.y && pPos->y != g_aBlock[nCntBlock].pos.y)
				{
					fDistanceY = g_aBlock[nCntBlock].pos.y + g_aBlockModel[g_aBlock[nCntBlock].type].vtxMax.y;
					return fDistanceY;
				}
			}
		}
	}

	// どこにも乗っていない場合はメッシュフィールド上に配置
	fDistanceY = pMeshField->pos.y;
	return fDistanceY;
}
