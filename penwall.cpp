//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[penwall.cpp]
//
//======================================================================================
#include "main.h"
#include "block.h"
#include "player.h"
#include "penwall.h"
#include "meshfield.h"
#include "particle.h"
#include "shadow.h"
#include "goal.h"
#include "color.h"

// マクロ定義
#define NUM_PENWALL	(PENWALLTYPE_MAX)	// モデルの数
#define BLANK		(0.001f)			// 空白
#define SHADOW_000	(20.0f)				// 影の大きさ	
#define DEFALT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN		(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// ペンの壁の大きさの初期化値(最小)
#define VTX_MAX		(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// ペンの壁の大きさの初期化値(最大)

// テクスチャの読み込み
const char* c_apFilenamePenWall[NUM_PENWALL] =
{
	"data\\MODEL\\penwall\\penwall_000.x",
	"data\\MODEL\\penwall\\penwall_001.x",
	"data\\MODEL\\penwall\\penwall_002.x",
	"data\\MODEL\\penwall\\penwall_003.x",
	"data\\MODEL\\penwall\\penwall_004.x",
	"data\\MODEL\\penwall\\penwall_005.x",
};

// グローバル変数
PenWallModel g_aPenWallModel[NUM_PENWALL];		// モデルの種類を管理
PenWall g_aPenModel[MAX_PENWALL];		// ペンの壁の情報を格納

//======================================================================================
// ペンの壁の初期化処理
//======================================================================================
void InitPenWall(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ
	BYTE* pVtxBuff;				// 頂点バッファへのポインタ

	// モデル情報の初期化
	for (int nCntModel = RESET_DATA; nCntModel < NUM_PENWALL; nCntModel++)
	{
		g_aPenWallModel[nCntModel].pMesh = NULL;
		g_aPenWallModel[nCntModel].pBuffMat = NULL;
		g_aPenWallModel[nCntModel].dwNumMat = RESET_DATA;
		g_aPenWallModel[nCntModel].vtxMax = VTX_MAX;
		g_aPenWallModel[nCntModel].vtxMin = VTX_MIN;
	}

	// Xファイルの読み込み
	for (int nCntModel = RESET_DATA; nCntModel < NUM_PENWALL; nCntModel++)
	{
		D3DXVECTOR3 vtxMin = VTX_MIN;	// ペンの壁の大きさをローカルで保存
		D3DXVECTOR3 vtxMax = VTX_MAX;	// ペンの壁の大きさをローカルで保存

		D3DXLoadMeshFromX(c_apFilenamePenWall[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_aPenWallModel[nCntModel].pBuffMat, NULL, &g_aPenWallModel[nCntModel].dwNumMat, &g_aPenWallModel[nCntModel].pMesh);

		// 頂点数を取得
		nNumVtx = g_aPenWallModel[nCntModel].pMesh->GetNumVertices();

		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_aPenWallModel[nCntModel].pMesh->GetFVF());

		// 頂点バッファをロック
		g_aPenWallModel[nCntModel].pMesh->LockVertexBuffer(D3DLOCK_READONLY, (void**)&pVtxBuff);

		// ペンの壁の大きさを取得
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
		g_aPenWallModel[nCntModel].pMesh->UnlockVertexBuffer();

		// ペンの壁の当たり判定を各配列に代入
		g_aPenWallModel[nCntModel].vtxMin = vtxMin;
		g_aPenWallModel[nCntModel].vtxMax = vtxMax;

		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_aPenWallModel[nCntModel].pBuffMat->GetBufferPointer();

		// テクスチャの読み込み
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aPenWallModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_aPenWallModel[nCntModel].apTexture[nCntMat]);
			}
		}
	}

	// ペンの壁情報の初期化
	for (int nCntPenWall = RESET_DATA; nCntPenWall < MAX_PENWALL; nCntPenWall++)
	{
		g_aPenModel[nCntPenWall].pos = DEFALT;
		g_aPenModel[nCntPenWall].rot = DEFALT;
		g_aPenModel[nCntPenWall].type = PENWALLTYPE_WALLRED0;
		g_aPenModel[nCntPenWall].nIdxShadow = -1;
		g_aPenModel[nCntPenWall].fSize = g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.x;
		g_aPenModel[nCntPenWall].bUse = false;
	}
}

//======================================================================================
// ペンの壁の終了処理
//======================================================================================
void UninitPenWall(void)
{
	// メッシュの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_PENWALL; nCntModel++)
	{
		if (g_aPenWallModel[nCntModel].pMesh != NULL)
		{
			g_aPenWallModel[nCntModel].pMesh->Release();
			g_aPenWallModel[nCntModel].pMesh = NULL;
		}
	}

	// テクスチャの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_PENWALL; nCntModel++)
	{
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aPenWallModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_aPenWallModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_aPenWallModel[nCntModel].apTexture[nCntMat]->Release();
				g_aPenWallModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}
	}

	// マテリアルの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_PENWALL; nCntModel++)
	{
		if (g_aPenWallModel[nCntModel].pBuffMat != NULL)
		{
			g_aPenWallModel[nCntModel].pBuffMat->Release();
			g_aPenWallModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// ペンの壁の更新処理
//======================================================================================
void UpdatePenWall(void)
{
	MeshField* pMeshField = GetMeshField();
	for (int nCntPenWall = RESET_DATA; nCntPenWall < MAX_PENWALL; nCntPenWall++)
	{
		if (g_aPenModel[nCntPenWall].bUse == true)
		{
			// オブジェクトとの距離を指定
			float fHeight = DistanceShadow(&g_aPenModel[nCntPenWall].pos, g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin, g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax);

			// 影の色を指定
			SetShadowColorData(g_aPenModel[nCntPenWall].nIdxShadow, g_aPenModel[nCntPenWall].pos.y, fHeight);

			// 影の位置を更新
			SetPositionShadow(g_aPenModel[nCntPenWall].nIdxShadow, D3DXVECTOR3(g_aPenModel[nCntPenWall].pos.x, fHeight, g_aPenModel[nCntPenWall].pos.z));
		}
	}
}

//======================================================================================
// ペンの壁の描画処理
//======================================================================================
void DrawPenWall(void)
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

	for (int nCntPenWall = RESET_DATA; nCntPenWall < MAX_PENWALL; nCntPenWall++)
	{
		if (g_aPenModel[nCntPenWall].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aPenModel[nCntPenWall].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aPenModel[nCntPenWall].rot.y, g_aPenModel[nCntPenWall].rot.x, g_aPenModel[nCntPenWall].rot.z);
			D3DXMatrixMultiply(&g_aPenModel[nCntPenWall].mtxWorld, &g_aPenModel[nCntPenWall].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aPenModel[nCntPenWall].pos.x, g_aPenModel[nCntPenWall].pos.y, g_aPenModel[nCntPenWall].pos.z);
			D3DXMatrixMultiply(&g_aPenModel[nCntPenWall].mtxWorld, &g_aPenModel[nCntPenWall].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aPenModel[nCntPenWall].mtxWorld);

			// 現在のマテリアルを取得
			pDevice->GetMaterial(&matDef);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_aPenWallModel[g_aPenModel[nCntPenWall].type].pBuffMat->GetBufferPointer();

			for (int nCntMat = RESET_DATA; nCntMat < (int)g_aPenWallModel[g_aPenModel[nCntPenWall].type].dwNumMat; nCntMat++)
			{
				// 現在のマテリアルの色を保存
				fRed = pMat[nCntMat].MatD3D.Diffuse.r;
				fGreen = pMat[nCntMat].MatD3D.Diffuse.g;
				fBlue = pMat[nCntMat].MatD3D.Diffuse.b;

				if ((mode == MODE_GAME && pGoal->state == GOALSTATE_END))
				{
					pMat[nCntMat].MatD3D.Diffuse.r = 0.7f;
					pMat[nCntMat].MatD3D.Diffuse.g = 0.7f;
					pMat[nCntMat].MatD3D.Diffuse.b = 0.7f;
				}
				else
				{
					if ((g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLRED0 || g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLRED1) && pPlayer->bRedKey == true)
					{
						pMat[nCntMat].MatD3D.Diffuse.a = 0.7f;
					}
					else if ((g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLGREEN0 || g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLGREEN1) && pPlayer->bGreenKey == true)
					{
						pMat[nCntMat].MatD3D.Diffuse.a = 0.7f;
					}
					else if ((g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLCYAN0 || g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLCYAN1) && pPlayer->bCyanKey == true)
					{
						pMat[nCntMat].MatD3D.Diffuse.a = 0.7f;
					}
				}
				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				if ((mode == MODE_GAME && pGoal->state == GOALSTATE_END))
				{
					pDevice->SetTexture(0, NULL);
				}
				else
				{
					pDevice->SetTexture(0, g_aPenWallModel[g_aPenModel[nCntPenWall].type].apTexture[nCntMat]);
				}

				// ペンの壁パーツの描画
				g_aPenWallModel[g_aPenModel[nCntPenWall].type].pMesh->DrawSubset(nCntMat);	// ここでモデルの形を指定しているため、g_aPenWallModelの中身を設定する必要がある
			}

			// 保存していたマテリアルに戻す
			pDevice->SetMaterial(&matDef);
		}
	}
}

//======================================================================================
// ペンの壁を配置
//======================================================================================
void SetPenWall(D3DXVECTOR3 pos, D3DXVECTOR3 rot, PENWALLTYPE type)
{
	for (int nCntPenWall = RESET_DATA; nCntPenWall < MAX_PENWALL; nCntPenWall++)
	{
		if (g_aPenModel[nCntPenWall].bUse == false)
		{
			g_aPenModel[nCntPenWall].pos = pos;
			g_aPenModel[nCntPenWall].rot = rot;
			g_aPenModel[nCntPenWall].type = type;
			g_aPenModel[nCntPenWall].bUse = true;
			// 影のIDを設定
			switch (g_aPenModel[nCntPenWall].type)
			{
			case PENWALLTYPE_WALLRED0:		// 赤[正面]
				g_aPenModel[nCntPenWall].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 40.0f, 10.0f);
				break;

			case PENWALLTYPE_WALLRED1:		// 赤[左右]
				g_aPenModel[nCntPenWall].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 10.0f, 40.0f);
				break;
			
			case PENWALLTYPE_WALLGREEN0:	// 緑[正面]
				g_aPenModel[nCntPenWall].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 40.0f, 10.0f);
				break;

			case PENWALLTYPE_WALLGREEN1:	// 緑[左右]
				g_aPenModel[nCntPenWall].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 10.0f, 40.0f);
				break;

			case PENWALLTYPE_WALLCYAN0:		// シアン[正面]
				g_aPenModel[nCntPenWall].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 40.0f, 10.0f);
				break;

			case PENWALLTYPE_WALLCYAN1:		// シアン[左右]
				g_aPenModel[nCntPenWall].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 10.0f, 40.0f);
				break;
			}
		
			break;
		}
	}
}

//======================================================================================
// ペンの壁の情報を渡す
//======================================================================================
PenWall* GetPenWall(void)
{
	return &g_aPenModel[RESET_DATA];
}

//======================================================================================
// ペンの壁との当たり判定
//======================================================================================
bool CollisionPenWall(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax)
{
	Player* pPlayer = GetPlayer();
	float posX = pPlayer->pos.x;
	float posY = pPlayer->pos.y;
	float posZ = pPlayer->pos.z;
	bool bLand = false;

	for (int nCntPenWall = RESET_DATA; nCntPenWall < MAX_PENWALL; nCntPenWall++)
	{
		if (g_aPenModel[nCntPenWall].bUse == true)
		{
			if ((g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLRED0 && pPlayer->bRedKey == true) ||		// WALLRED && Redkey取得済み
				(g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLRED1 && pPlayer->bRedKey == true) ||
				(g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLGREEN0 && pPlayer->bGreenKey == true) ||	// WALLGREEN && GreenKey取得済み
				(g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLGREEN1 && pPlayer->bGreenKey == true) ||
				(g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLCYAN0 && pPlayer->bCyanKey == true) ||	// WALLCYAN && CyanKey取得済み
				(g_aPenModel[nCntPenWall].type == PENWALLTYPE_WALLCYAN1 && pPlayer->bCyanKey == true))	
			{

			}
			else
			{
				// ペンの壁の高度の範囲に収まっているとき、XZ方向の当たり判定を行う
				if (pPos->y + vtxMax.y > g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.y &&	// ペンの壁の下端より大きい
					pPos->y + vtxMin.y < g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.y)		// ペンの壁の上端より小さい
				{
					// X方向の当たり判定
					if (pPos->z + vtxMax.z > g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.z &&	// ペンの壁の手前より奥にいる
						pPos->z + vtxMin.z < g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.z)		// ペンの壁の奥より手前にいる
					{
						if (pPosOld->x + vtxMax.x < g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.x &&	// 前回の位置がペンの壁の左側より左にある &&
							pPos->x + vtxMax.x > g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.x)		// 今回の位置がペンの壁の左端より右にいる(めり込んでいる)
						{
							pPos->x = g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.x - vtxMax.x - BLANK;
							pMove->x = RESET_DATA;
						}
						if (pPosOld->x + vtxMin.x > g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.x &&	// 前回の位置がペンの壁の左側より左にある &&
							pPos->x + vtxMin.x < g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.x)		// 今回の位置がペンの壁の左端より右にいる(めり込んでいる)
						{
							pPos->x = g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.x - vtxMin.x + BLANK;
							pMove->x = RESET_DATA;
						}
					}

					// Z方向の当たり判定
					if (pPos->x + vtxMax.x > g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.x &&	// ペンの壁の左端より右にいる
						pPos->x + vtxMin.x < g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.x)		// ペンの壁の右端より左にいる
					{
						if (pPosOld->z + vtxMax.x <= g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.z &&	// 前回の位置がペンの壁の手前より前にある &&
							pPos->z + vtxMax.x >= g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.z)			// 今回の位置がペンの壁の手前より奥にいる(めり込んでいる)
						{
							pPos->z = g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.z - vtxMax.z;
							pMove->z = RESET_DATA;
						}
						if (pPosOld->z + vtxMin.z >= g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.z &&	// 前回の位置がペンの壁の奥より奥にある &&
							pPos->z + vtxMin.z <= g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.z)			// 今回の位置がペンの壁の奥より手前にいる(めり込んでいる)
						{
							pPos->z = g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.z - vtxMin.z;
							pMove->z = RESET_DATA;
						}
					}
				}

				if (pPos->x + vtxMax.x > g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.x &&	// ペンの壁の左端より右にいる
					pPos->x + vtxMin.x < g_aPenModel[nCntPenWall].pos.x + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.x &&	// ペンの壁の右端より左にいる
					pPos->z + vtxMax.z > g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.z &&	// ペンの壁の手前より奥にいる
					pPos->z + vtxMin.z < g_aPenModel[nCntPenWall].pos.z + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.z)		// ペンの壁の奥より手前にいる
				{
					if (pPosOld->y + vtxMax.y > g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.y &&	// 前回の位置がペンの壁の上端より上にある
						pPos->y + vtxMin.y < g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.y)		// 今回の位置がペンの壁の上端より下にある
					{
						pPos->y = g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMax.y - vtxMin.y;
						pMove->y = RESET_DATA;
						bLand = true;
					}
					if (pPosOld->y + vtxMax.y < g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.y &&	// 前回の位置がペンの壁の下端より下にある
						pPos->y + vtxMax.y > g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.y)		// 今回の位置がペンの壁の下端より上にある
					{
						pPos->y = g_aPenModel[nCntPenWall].pos.y + g_aPenWallModel[g_aPenModel[nCntPenWall].type].vtxMin.y - vtxMax.y;
						pMove->y = RESET_DATA;
					}
				}
			}
		}
	}
	return bLand;
}
