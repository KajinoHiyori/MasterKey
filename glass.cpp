//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[glass.cpp]
//
//======================================================================================
#include "main.h"
#include "glass.h"
#include "player.h"
#include "meshfield.h"
#include "goal.h"
#include "shadow.h"
#include "color.h"

// マクロ定義
#define NUM_GLASS	(GLASSTYPE_MAX)	// モデルの数
#define BLANK		(0.001f)	// 空白
#define DEFAULT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN		(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// ガラス戸の大きさの初期化値(最小)
#define VTX_MAX		(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// ガラス戸の大きさの初期化値(最大)
#define SHADOW_000	(30.0f)		// 影の大きさ
#define ROTATE		(0.01f)		// 回転量
#define MOVE		(5.0f)		// 移動量

// テクスチャの読み込み
const char* c_apFilenameGlass[MAX_GLASS] =
{
	"data\\MODEL\\glass\\glass_001.x",	// ガラス戸[1]
	"data\\MODEL\\glass\\glass_002.x",	// ガラス戸[2]
	"data\\MODEL\\glass\\glass_003.x",	// ガラス戸[2]
};

// グローバル変数
GlassModel g_aModel[NUM_GLASS];	// モデルの種類を管理
Glass g_aGlass[MAX_GLASS];		// ガラス戸の情報を格納

//======================================================================================
// ガラス戸の初期化処理
//======================================================================================
void InitGlass(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ
	BYTE* pVtxBuff;				// 頂点バッファへのポインタ

	// モデル情報の初期化
	for (int nCntModel = RESET_DATA; nCntModel < NUM_GLASS; nCntModel++)
	{
		g_aModel[nCntModel].pMesh = NULL;
		g_aModel[nCntModel].pBuffMat = NULL;
		g_aModel[nCntModel].dwNumMat = RESET_DATA;
		g_aModel[nCntModel].vtxMax = VTX_MAX;
		g_aModel[nCntModel].vtxMin = VTX_MIN;
	}

	// Xファイルの読み込み
	for (int nCntModel = RESET_DATA; nCntModel < NUM_GLASS; nCntModel++)
	{
		D3DXVECTOR3 vtxMin = VTX_MIN;	// ガラス戸の大きさをローカルで保存
		D3DXVECTOR3 vtxMax = VTX_MAX;	// ガラス戸の大きさをローカルで保存

		D3DXLoadMeshFromX(c_apFilenameGlass[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_aModel[nCntModel].pBuffMat, NULL, &g_aModel[nCntModel].dwNumMat, &g_aModel[nCntModel].pMesh);

		// 頂点数を取得
		nNumVtx = g_aModel[nCntModel].pMesh->GetNumVertices();

		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_aModel[nCntModel].pMesh->GetFVF());

		// 頂点バッファをロック
		g_aModel[nCntModel].pMesh->LockVertexBuffer(D3DLOCK_READONLY, (void**)&pVtxBuff);

		// ガラス戸の大きさを取得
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
		g_aModel[nCntModel].pMesh->UnlockVertexBuffer();

		// ガラス戸の当たり判定を各配列に代入
		g_aModel[nCntModel].vtxMin = vtxMin;
		g_aModel[nCntModel].vtxMax = vtxMax;

		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_aModel[nCntModel].pBuffMat->GetBufferPointer();

		// テクスチャの読み込み
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_aModel[nCntModel].apTexture[nCntMat]);
			}
		}
	}

	// ガラス戸情報の初期化
	for (int nCntGlass = RESET_DATA; nCntGlass < MAX_GLASS; nCntGlass++)
	{
		g_aGlass[nCntGlass].pos = DEFAULT;
		g_aGlass[nCntGlass].rot = DEFAULT;
		g_aGlass[nCntGlass].type = GLASSTYPE_000;
		g_aGlass[nCntGlass].nIdxShadow = -1;
		g_aGlass[nCntGlass].fSize = g_aModel[g_aGlass[nCntGlass].type].vtxMax.x;
		g_aGlass[nCntGlass].bUse = false;
	}
}

//======================================================================================
// ガラス戸の終了処理
//======================================================================================
void UninitGlass(void)
{
	// メッシュの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_GLASS; nCntModel++)
	{
		if (g_aModel[nCntModel].pMesh != NULL)
		{
			g_aModel[nCntModel].pMesh->Release();
			g_aModel[nCntModel].pMesh = NULL;
		}
	}

	// テクスチャの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_GLASS; nCntModel++)
	{
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_aModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_aModel[nCntModel].apTexture[nCntMat]->Release();
				g_aModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}
	}

	// マテリアルの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_GLASS; nCntModel++)
	{
		if (g_aModel[nCntModel].pBuffMat != NULL)
		{
			g_aModel[nCntModel].pBuffMat->Release();
			g_aModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// ガラス戸の更新処理
//======================================================================================
void UpdateGlass(void)
{
	MeshField* pMeshField = GetMeshField();
	Goal* pGoal = GetGoal();

	for (int nCntGlass = RESET_DATA; nCntGlass < MAX_GLASS; nCntGlass++)
	{
		if (g_aGlass[nCntGlass].bUse == true)
		{
			if (g_aGlass[nCntGlass].type != GLASSTYPE_002)
			{ // 天井のガラスには影の指定無し
				// 影の位置を更新
				SetPositionShadow(g_aGlass[nCntGlass].nIdxShadow, D3DXVECTOR3(g_aGlass[nCntGlass].pos.x, pMeshField->pos.y + 1.0f, g_aGlass[nCntGlass].pos.z));
			}
			if (pGoal->state == GOALSTATE_GOALAFTER)
			{
				// ゴールが非表示になったらガラス戸を倒す
				switch (nCntGlass)
				{
				case 0:	// 奥の壁
					g_aGlass[nCntGlass].rot.x += ROTATE;
					break;

				case 1:	// 手前の壁
					g_aGlass[nCntGlass].rot.x -= ROTATE;
					break;

				case 2:	// 左の壁
					g_aGlass[nCntGlass].rot.z += ROTATE;
					break;

				case 3:	// 右の壁
					g_aGlass[nCntGlass].rot.z -= ROTATE;
					break;

				case 4:	// 蓋
					g_aGlass[nCntGlass].pos.y += MOVE;
					break;
				}

				// 一定の角度回転したら全てのガラス戸を非表示にする
				if (g_aGlass[nCntGlass].rot.x >= D3DX_PI / 2)
				{
					for (int nCnt = RESET_DATA; nCnt < MAX_GLASS; nCnt++)
					{
						g_aGlass[nCnt].bUse = false;
						if (g_aGlass[nCntGlass].type != GLASSTYPE_002)
						{ // 天井のガラスには影の指定無し
							// 影を非表示にする
							ResetShadow(g_aGlass[nCnt].nIdxShadow);
						}
					}
					pGoal->state = GOALSTATE_END;	// ゴール済にする
				}
			}
		}
	}
}

//======================================================================================
// ガラス戸の描画処理
//======================================================================================
void DrawGlass(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ

	for (int nCntGlass = RESET_DATA; nCntGlass < MAX_GLASS; nCntGlass++)
	{
		if (g_aGlass[nCntGlass].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aGlass[nCntGlass].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aGlass[nCntGlass].rot.y, g_aGlass[nCntGlass].rot.x, g_aGlass[nCntGlass].rot.z);
			D3DXMatrixMultiply(&g_aGlass[nCntGlass].mtxWorld, &g_aGlass[nCntGlass].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aGlass[nCntGlass].pos.x, g_aGlass[nCntGlass].pos.y, g_aGlass[nCntGlass].pos.z);
			D3DXMatrixMultiply(&g_aGlass[nCntGlass].mtxWorld, &g_aGlass[nCntGlass].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aGlass[nCntGlass].mtxWorld);

			// 現在のマテリアルを取得
			pDevice->GetMaterial(&matDef);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_aModel[g_aGlass[nCntGlass].type].pBuffMat->GetBufferPointer();

			for (int nCntMat = RESET_DATA; nCntMat < (int)g_aModel[g_aGlass[nCntGlass].type].dwNumMat; nCntMat++)
			{
				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				pDevice->SetTexture(0, g_aModel[g_aGlass[nCntGlass].type].apTexture[nCntMat]);

				// ガラス戸パーツの描画
				g_aModel[g_aGlass[nCntGlass].type].pMesh->DrawSubset(nCntMat);	// ここでモデルの形を指定しているため、g_aModelの中身を設定する必要がある
			}

			// 保存していたマテリアルに戻す
			pDevice->SetMaterial(&matDef);
		}
	}
}

//======================================================================================
// ガラス戸を配置
//======================================================================================
void SetGlass(D3DXVECTOR3 pos, D3DXVECTOR3 rot, GLASSTYPE type)
{
	for (int nCntGlass = RESET_DATA; nCntGlass < MAX_GLASS; nCntGlass++)
	{
		if (g_aGlass[nCntGlass].bUse == false)
		{
			g_aGlass[nCntGlass].pos = pos;
			g_aGlass[nCntGlass].rot = rot;
			g_aGlass[nCntGlass].type = type;
			g_aGlass[nCntGlass].bUse = true;
			switch (g_aGlass[nCntGlass].type)
			{
			case GLASSTYPE_000:	// 正面
				g_aGlass[nCntGlass].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 150.0f, 5.0f);
				break;

			case GLASSTYPE_001:	// 左右
				g_aGlass[nCntGlass].nIdxShadow = SetShadow(SHADOWTYPE_SQUARE, 5.0f, 150.0f);
				break;

			case GLASSTYPE_002:	// 天井
				// 影を持たない
				break;
			}
			break;
		}
	}
}

//======================================================================================
// ガラス戸の情報を渡す
//======================================================================================
Glass* GetGlass(void)
{
	return &g_aGlass[RESET_DATA];
}
