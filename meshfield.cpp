//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[meshMeshField.cpp]
//
//======================================================================================
#include "meshfield.h"
#include "input.h"
#include "color.h"

// マクロ定義
#define DIVISION_W	(4)														// 横の分割数
#define DIVISION_D	(4)														// 奥行の分割数
#define WIDTH_SIZE	(DIVISION_W + 1)										// 横幅の大きさ
#define DEPTH_SIZE	(DIVISION_D + 1)										// 奥行きの大きさ
#define PRIMITIVE	(DIVISION_W * DIVISION_D * 2 + (DIVISION_D - 1) * 4)	// プリミティブ数
#define INDEX		(PRIMITIVE + 2)											// インデックス数
#define VERTEX		(WIDTH_SIZE * DEPTH_SIZE)								// 頂点数
#define HEIGHT		(0.0f)	// 高さ
#define MOVE		(1.5f)		// 移動量
#define ROTATE		(0.05f)		// 回転量
#define NORMAL	(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 基本の法線

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureMeshField = NULL;	// テクスチャへのポインタ
MeshField g_meshField;

//======================================================================================
// メッシュフィールドの初期化処理
//======================================================================================
void InitMeshField(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\field.jpg", &g_pTextureMeshField);

	// 初期化
	g_meshField.pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_meshField.rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
	g_meshField.pVtxBuff = NULL;
	g_meshField.pIdxBuff = NULL;
	g_meshField.bUse = false;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * VERTEX,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,									// 頂点フォーマット
		D3DPOOL_MANAGED,
		&g_meshField.pVtxBuff,
		NULL);

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_meshField.pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntDepth = RESET_DATA; nCntDepth < DEPTH_SIZE; nCntDepth++, pVtx += WIDTH_SIZE)
	{
		for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
		{
			// 頂点座標の設定
			pVtx[nCntWidth].pos.x = FIELD_SIZE / DIVISION_W * nCntWidth - FIELD_SIZE / DIVISION_W * DIVISION_W / 2;
			pVtx[nCntWidth].pos.y = 0.0f;
			pVtx[nCntWidth].pos.z = FIELD_SIZE / DIVISION_D * -nCntDepth + FIELD_SIZE / DIVISION_D * DIVISION_D / 2;

			// テクスチャ座標の設定
			pVtx[nCntWidth].tex.x = (float)(nCntWidth) / (float)WIDTH_SIZE;
			pVtx[nCntWidth].tex.y = (float)(nCntDepth) / (float)DEPTH_SIZE;

			// 法線の設定
			pVtx[nCntWidth].nor = NORMAL;

			// 頂点カラーの設定
			pVtx[nCntWidth].col = COLOR_WHITE;
		}
	}

	// 頂点バッファをアンロック
	g_meshField.pVtxBuff->Unlock();

	// インデックスバッファの生成
	pDevice->CreateIndexBuffer(sizeof(WORD) * INDEX,	// 確保するバッファのサイズ
								D3DUSAGE_WRITEONLY,
								D3DFMT_INDEX16,
								D3DPOOL_MANAGED,
								&g_meshField.pIdxBuff,
								NULL);

	WORD* pIdx;	// インデックス情報へのポインタ	
	// インデックスバッファをロックし、頂点番号へのポインタを取得
	g_meshField.pIdxBuff->Lock(0, 0, (void**)&pIdx, 0);

	int nCntDepth = RESET_DATA;	// 段ずれの回数をカウント

	// 頂点番号データを設定
	for (int nCntVtx = RESET_DATA; nCntVtx < INDEX / 2; nCntVtx++)
	{
		if (nCntVtx == RESET_DATA)
		{
			pIdx[0] = nCntVtx + WIDTH_SIZE;
			pIdx[1] = nCntVtx;
		}
		else if (nCntVtx % (DIVISION_W + 2) == WIDTH_SIZE)
		{
			nCntDepth++;	// 段ずれの回数を追加
			pIdx[0] = nCntVtx - nCntDepth;
			pIdx[1] = nCntVtx - nCntDepth + (DIVISION_W + 2);
		}
		else
		{
			pIdx[0] = nCntVtx - nCntDepth + WIDTH_SIZE;
			pIdx[1] = nCntVtx - nCntDepth;
		}
		pIdx += 2;
	}

	// インデックスバッファをアンロック
	g_meshField.pIdxBuff->Unlock();

	// フィールドの設定
	SetMeshField(D3DXVECTOR3(0.0f, -57.0f, 0.0f), D3DXVECTOR3(0.0f, 0.0f, 0.0f));
}

//======================================================================================
// メッシュフィールドの終了処理
//======================================================================================
void UninitMeshField(void)
{
	// テクスチャの破棄
	if (g_pTextureMeshField != NULL)
	{
		g_pTextureMeshField->Release();
		g_pTextureMeshField = NULL;
	}
	
	// 頂点バッファの破棄
	if (g_meshField.pVtxBuff != NULL)
	{
		g_meshField.pVtxBuff->Release();
		g_meshField.pVtxBuff = NULL;
	}

	// インデックスバッファの破棄
	if (g_meshField.pIdxBuff != NULL)
	{
		g_meshField.pIdxBuff->Release();
		g_meshField.pIdxBuff = NULL;
	}
}

//======================================================================================
// メッシュフィールドの更新処理
//======================================================================================
void UpdateMeshField(void)
{
	
}

//======================================================================================
// メッシュフィールドの描画処理
//======================================================================================
void DrawMeshField(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	if (g_meshField.bUse == true)
	{
		// ワールドマトリックスの初期化(デフォルトの値にする)
		D3DXMatrixIdentity(&g_meshField.mtxWorld);

		// 向きを反映
		D3DXMatrixRotationYawPitchRoll(&mtxRot, g_meshField.rot.y, g_meshField.rot.x, g_meshField.rot.z);
		D3DXMatrixMultiply(&g_meshField.mtxWorld, &g_meshField.mtxWorld, &mtxRot);

		// 位置を反映
		D3DXMatrixTranslation(&mtxTrans, g_meshField.pos.x, g_meshField.pos.y, g_meshField.pos.z);
		D3DXMatrixMultiply(&g_meshField.mtxWorld, &g_meshField.mtxWorld, &mtxTrans);

		// ワールドマトリックスの設定
		pDevice->SetTransform(D3DTS_WORLD, &g_meshField.mtxWorld);

		// 頂点バッファをデータストリームに設定
		pDevice->SetStreamSource(0, g_meshField.pVtxBuff, 0, sizeof(VERTEX_3D));

		// インデックスバッファをデータストリームに設定
		pDevice->SetIndices(g_meshField.pIdxBuff);

		// 頂点フォーマットの設定
		pDevice->SetFVF(FVF_VERTEX_3D);

		// テクスチャの設定
		pDevice->SetTexture(0, g_pTextureMeshField);

		// メッシュフィールドの描画
		pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP,
			0,
			0,
			VERTEX,			// 必要な頂点数
			0,
			PRIMITIVE);		// 描画するプリミティブの数
	}
}

//======================================================================================
// メッシュフィールドの設置
//======================================================================================
void SetMeshField(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	if (g_meshField.bUse == false)
	{
		g_meshField.pos = pos;
		g_meshField.rot = rot;
		g_meshField.bUse = true;
	}
}

//======================================================================================
// メッシュフィールドの座標を渡す
//======================================================================================
MeshField* GetMeshField(void)
{
	return &g_meshField;
}
