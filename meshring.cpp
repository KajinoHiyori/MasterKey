//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[meshring.cpp]
//
//======================================================================================
#include "meshring.h"
#include "input.h"
#include "color.h"

// マクロ定義
#define MAX_RING	(128)				// リングの最大数
#define DIVISION_W	(8)				// 横の分割数
#define DIVISION_D	(2)					// 高さの分割数
#define WIDTH_SIZE	(DIVISION_W + 1)	// 横幅の大きさ
#define DEPTH_SIZE	(DIVISION_D + 1)	// 奥行きの大きさ
#define PRIMITIVE	(DIVISION_W * DIVISION_D * 2 + (DIVISION_D - 1) * 4)	// プリミティブ数
#define INDEX		(PRIMITIVE + 2)				// インデックス数
#define VERTEX		(WIDTH_SIZE * DEPTH_SIZE)	// 頂点数

#define SIZE		(100.0f)	// 高さ
#define LIFE		(30)		// 寿命
#define MOVE		(1.5f)		// 移動量
#define ROTATE		(0.05f)		// 回転量
#define INSIDE		(3.0f)		// 内側の増加量
#define OUTSIDE		(1.5f)		// 内側の増加量
#define NORMAL		(D3DXVECTOR3(0.0f, 0.0f, -1.0f))	// 法線
#define DEFAULT		(D3DXVECTOR3(0.0f, 0.0f, 0.0f))		// デフォルト
#define POS			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))		// 位置

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureMeshRing = NULL;	// テクスチャへのポインタ
MeshRing g_aMeshRing[MAX_RING];

//======================================================================================
// リングの初期化処理
//======================================================================================
void InitMeshRing(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\socks.png", &g_pTextureMeshRing);

	// 初期化
	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++)
	{
		g_aMeshRing[nCntRing].pos = DEFAULT;
		g_aMeshRing[nCntRing].rot = DEFAULT;
		g_aMeshRing[nCntRing].pVtxBuff = NULL;
		g_aMeshRing[nCntRing].pIdxBuff = NULL;
		g_aMeshRing[nCntRing].type = RINGTYPE_NONE;
		g_aMeshRing[nCntRing].colInside = COLOR_WHITE;
		g_aMeshRing[nCntRing].colOutside = COLOR_WHITE;
		g_aMeshRing[nCntRing].fInside = SIZE;
		g_aMeshRing[nCntRing].fOutside = SIZE;
		g_aMeshRing[nCntRing].nLife = LIFE;
		g_aMeshRing[nCntRing].bUse = false;
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * VERTEX * MAX_RING,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,									// 頂点フォーマット
		D3DPOOL_MANAGED,
		&g_aMeshRing[RESET_DATA].pVtxBuff,
		NULL);

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_aMeshRing[RESET_DATA].pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++)
	{
		for (int nCntDepth = RESET_DATA; nCntDepth < DEPTH_SIZE; nCntDepth++, pVtx += WIDTH_SIZE)
		{
			if (nCntDepth == RESET_DATA)
			{
				for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
				{
					// 頂点座標の設定
					pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * (nCntDepth + 1) * g_aMeshRing[nCntRing].fInside;
					pVtx[nCntWidth].pos.y = 0.0f;
					pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * (nCntDepth + 1) * g_aMeshRing[nCntRing].fInside;

					// テクスチャ座標の設定
					pVtx[nCntWidth].tex.x = (float)nCntWidth / DIVISION_W;
					pVtx[nCntWidth].tex.y = (float)nCntDepth / (DIVISION_D);

					// 法線の設定
					pVtx[nCntWidth].nor = NORMAL;

					// 頂点カラーの設定
					pVtx[nCntWidth].col = g_aMeshRing[nCntRing].colInside;
				}
			}
			else
			{
				for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
				{
					// 頂点座標の設定
					pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * (nCntDepth + 1) * g_aMeshRing[nCntRing].fOutside;
					pVtx[nCntWidth].pos.y = 0.0f;																						
					pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * (nCntDepth + 1) * g_aMeshRing[nCntRing].fOutside;

					// テクスチャ座標の設定
					pVtx[nCntWidth].tex.x = (float)nCntWidth / DIVISION_W;
					pVtx[nCntWidth].tex.y = (float)nCntDepth / (DIVISION_D);

					// 法線の設定
					pVtx[nCntWidth].nor = NORMAL;

					// 頂点カラーの設定
					pVtx[nCntWidth].col = g_aMeshRing[nCntRing].colOutside;
				}
			}
		}
	}

	// 頂点バッファをアンロック
	g_aMeshRing[RESET_DATA].pVtxBuff->Unlock();

	// インデックスバッファの生成
	pDevice->CreateIndexBuffer(sizeof(WORD) * INDEX * MAX_RING,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		D3DFMT_INDEX16,
		D3DPOOL_MANAGED,
		&g_aMeshRing[RESET_DATA].pIdxBuff,
		NULL);

	WORD* pIdx;	// インデックス情報へのポインタ	
	// インデックスバッファをロックし、頂点番号へのポインタを取得
	g_aMeshRing[RESET_DATA].pIdxBuff->Lock(0, 0, (void**)&pIdx, 0);

	// 頂点番号データを設定
	int nCntDepth = RESET_DATA;	// 段ずれの回数をカウント

	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++)
	{
		for (int nCntVtx = RESET_DATA; nCntVtx < INDEX / 2; nCntVtx++)
		{
			if (nCntVtx % (DIVISION_W + 2) == WIDTH_SIZE)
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
	}
	// インデックスバッファをアンロック
	g_aMeshRing[RESET_DATA].pIdxBuff->Unlock();
}

//======================================================================================
// リングの終了処理
//======================================================================================
void UninitMeshRing(void)
{
	// テクスチャの破棄
	if (g_pTextureMeshRing != NULL)
	{
		g_pTextureMeshRing->Release();
		g_pTextureMeshRing = NULL;
	}
	
	// 頂点バッファの破棄
	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++)
	{
		if (g_aMeshRing[nCntRing].pVtxBuff != NULL)
		{
			g_aMeshRing[nCntRing].pVtxBuff->Release();
			g_aMeshRing[nCntRing].pVtxBuff = NULL;
		}

		// インデックスバッファの破棄
		if (g_aMeshRing[nCntRing].pIdxBuff != NULL)
		{
			g_aMeshRing[nCntRing].pIdxBuff->Release();
			g_aMeshRing[nCntRing].pIdxBuff = NULL;
		}
	}
}

//======================================================================================
// リングの更新処理
//======================================================================================
void UpdateMeshRing(void)
{
	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_aMeshRing[RESET_DATA].pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++, pVtx += WIDTH_SIZE * 2)
	{
		if (g_aMeshRing[nCntRing].bUse == true)
		{
			// 各種数値の変更
			g_aMeshRing[nCntRing].fInside += INSIDE;
			g_aMeshRing[nCntRing].fOutside += OUTSIDE;
			g_aMeshRing[nCntRing].nLife --;
			g_aMeshRing[nCntRing].colInside.a -= 0.1f;
			g_aMeshRing[nCntRing].colOutside.a -= 0.1f;

			// 寿命の管理
			if (g_aMeshRing[nCntRing].nLife <= RESET_DATA || (g_aMeshRing[nCntRing].fInside >= g_aMeshRing[nCntRing].fOutside))
			{
				g_aMeshRing[nCntRing].bUse = false;
			}
			else
			{
				for (int nCntDepth = RESET_DATA; nCntDepth < DEPTH_SIZE; nCntDepth++, pVtx += WIDTH_SIZE)
				{
					if (nCntDepth == RESET_DATA)
					{
						for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
						{
							// 頂点座標の設定
							pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fInside;
							pVtx[nCntWidth].pos.y = 0.0f;
							pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fInside;

							// テクスチャ座標の設定
							pVtx[nCntWidth].tex.x = (float)nCntWidth / DIVISION_W;
							pVtx[nCntWidth].tex.y = (float)nCntDepth / (DIVISION_D);
						}
					}
					else
					{
						for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
						{
							// 頂点座標の設定
							pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fOutside;
							pVtx[nCntWidth].pos.y = 0.0f;
							pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fOutside;

							// テクスチャ座標の設定
							pVtx[nCntWidth].tex.x = (float)nCntWidth / DIVISION_W;
							pVtx[nCntWidth].tex.y = (float)nCntDepth / (DIVISION_D);
						}
					}
				}
			}
		}
	}

	// 頂点バッファをアンロック
	g_aMeshRing[RESET_DATA].pVtxBuff->Unlock();
}

//======================================================================================
// リングの描画処理
//======================================================================================
void DrawMeshRing(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// アルファブレンディングを加算合成に設定
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++)
	{
		if (g_aMeshRing[nCntRing].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aMeshRing[nCntRing].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aMeshRing[nCntRing].rot.y, g_aMeshRing[nCntRing].rot.x, g_aMeshRing[nCntRing].rot.z);
			D3DXMatrixMultiply(&g_aMeshRing[nCntRing].mtxWorld, &g_aMeshRing[nCntRing].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aMeshRing[nCntRing].pos.x, g_aMeshRing[nCntRing].pos.y, g_aMeshRing[nCntRing].pos.z);
			D3DXMatrixMultiply(&g_aMeshRing[nCntRing].mtxWorld, &g_aMeshRing[nCntRing].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aMeshRing[nCntRing].mtxWorld);

			// 頂点バッファをデータストリームに設定
			pDevice->SetStreamSource(0, g_aMeshRing[nCntRing].pVtxBuff, 0, sizeof(VERTEX_3D));

			// インデックスバッファをデータストリームに設定
			pDevice->SetIndices(g_aMeshRing[nCntRing].pIdxBuff);

			// 頂点フォーマットの設定
			pDevice->SetFVF(FVF_VERTEX_3D);

			// テクスチャの設定
			pDevice->SetTexture(0, NULL);

			// リングの描画
			pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP,
				0,
				0,
				VERTEX,			// 必要な頂点数
				0,
				PRIMITIVE);		// 描画するプリミティブの数
		}
	}

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// アルファブレンディングを元に戻す
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}

//======================================================================================
// リングの設置
//======================================================================================
void SetMeshRing(D3DXVECTOR3 pos, D3DXVECTOR3 rot, RINGTYPE type, float fInside, float fOutside, int nLife)
{
	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_aMeshRing[RESET_DATA].pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntRing = RESET_DATA; nCntRing < MAX_RING; nCntRing++)
	{
		if (g_aMeshRing[nCntRing].bUse == false)
		{
			pVtx += (nCntRing * WIDTH_SIZE);	// ポインタを進める

			// 各種数値の格納
			g_aMeshRing[nCntRing].pos = pos;
			g_aMeshRing[nCntRing].pos.y += 0.1f;	// ちらつきを軽減
			g_aMeshRing[nCntRing].rot = rot;
			g_aMeshRing[nCntRing].type = type;
			g_aMeshRing[nCntRing].nLife = nLife;
			g_aMeshRing[nCntRing].fInside = fInside;
			g_aMeshRing[nCntRing].fOutside = fOutside;

			switch (g_aMeshRing[nCntRing].type)
			{
			case RINGTYPE_LANDING:	// 着地
				g_aMeshRing[nCntRing].colInside = COLOR_ORANGE;
				g_aMeshRing[nCntRing].colOutside = COLOR_RED_ALPHA;
				break;
			}
			
			g_aMeshRing[nCntRing].bUse = true;

			for (int nCntDepth = RESET_DATA; nCntDepth < DEPTH_SIZE; nCntDepth++, pVtx += WIDTH_SIZE)
			{
				if (nCntDepth == RESET_DATA)
				{
					for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
					{
						// 頂点座標の設定
						pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fInside;
						pVtx[nCntWidth].pos.y = 0.0f;										    
						pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fInside;

						// テクスチャ座標の設定
						pVtx[nCntWidth].tex.x = (float)nCntWidth / DIVISION_W;
						pVtx[nCntWidth].tex.y = (float)nCntDepth / (DIVISION_D);

						// 法線の設定
						pVtx[nCntWidth].nor = NORMAL;

						// 頂点カラーの設定
						pVtx[nCntWidth].col = g_aMeshRing[nCntRing].colInside;
					}
				}
				else
				{
					for (int nCntWidth = RESET_DATA; nCntWidth < WIDTH_SIZE; nCntWidth++)
					{
						// 頂点座標の設定
						pVtx[nCntWidth].pos.x = sinf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fOutside;
						pVtx[nCntWidth].pos.y = 0.0f;
						pVtx[nCntWidth].pos.z = cosf(-D3DX_PI / (DIVISION_W / 2) * (nCntWidth)) * g_aMeshRing[nCntRing].fOutside;

						// テクスチャ座標の設定
						pVtx[nCntWidth].tex.x = (float)nCntWidth / DIVISION_W;
						pVtx[nCntWidth].tex.y = (float)nCntDepth / (DIVISION_D);

						// 法線の設定
						pVtx[nCntWidth].nor = NORMAL;

						// 頂点カラーの設定
						pVtx[nCntWidth].col = g_aMeshRing[nCntRing].colOutside;
					}
				}
			}
			break;
		}
	}

	// 頂点バッファをアンロック
	g_aMeshRing[RESET_DATA].pVtxBuff->Unlock();
}

//======================================================================================
// リングの座標を渡す
//======================================================================================
MeshRing *GetMeshRing(void)
{
	return &g_aMeshRing[RESET_DATA];
}