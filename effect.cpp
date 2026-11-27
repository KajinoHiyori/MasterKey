//======================================================================================
// 
// エフェクト処理[effect.h]
// Author : MatuhasiEito
// Author : KajinoHiyori
//
//======================================================================================
#include "main.h"
#include "effect.h"
#include "camera.h"
#include "block.h"
#include "input.h"
#include "color.h"

// マクロ定義
#define WIDTH			(2.0f)							// 幅
#define DEPTH			(2.0f)							// 奥行
#define HEIGHT			(2.0f)							// 高さ
#define SHADOW			(3.0f)							// 影の大きさ
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 基本の法線
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// 基本の座標
#define MOVE			(1.0f)							// 移動量
#define SPEED			(0.05f)							// 回転量
#define SHOT			(10.0f)							// 発射位置
#define LOW_SPEED		(0.10f)							// 最低速度
#define HIGHT_SPEED		(10.0f)							// 最高速度
#define LIFE			(100)							// 寿命
#define SIZE			(0.5f)							// 大きさ
#define SIZE_CAHNGE		(0.2f)							// 大きさの変更
#define MAX_SIZE		(15.0f)							// 大きさの最大
#define ALPHA_CHANGE	(0.025f)						// アルファ値の変更
#define RESULT_GRAVITY	(0.25f)							// リザルトでの重力
#define GRAVITY			(0.75f)							// 重力
#define SMOKE			(0.1f)							// 煙の上昇
#define MAX_TEXTURE		(1)

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureEffect[MAX_TEXTURE] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffEffect = NULL;	// 頂点バッファへのポインタ
Effect g_aEffect[MAX_EFFECT];

//======================================================================================
// エフェクトの初期化処理
//======================================================================================
void InitEffect(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\shadow000.jpg", &g_pTextureEffect[EFFECTTEXTURE_SHADOW]);

	// 初期化
	for (int nCntEffect = RESET_DATA; nCntEffect < MAX_EFFECT; nCntEffect++)
	{
		g_aEffect[nCntEffect].pos = DEFAULT;
		g_aEffect[nCntEffect].move = DEFAULT;
		g_aEffect[nCntEffect].col = COLOR_WHITE;
		g_aEffect[nCntEffect].type = EFFECTTYPE_NONE;
		g_aEffect[nCntEffect].texture = EFFECTTEXTURE_SHADOW;
		g_aEffect[nCntEffect].fRotY = RESET_DATA;
		g_aEffect[nCntEffect].fSize = SIZE;
		g_aEffect[nCntEffect].nLife = LIFE;
		g_aEffect[nCntEffect].bUse = false;
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * 4 * MAX_EFFECT,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,									// 頂点フォーマット
		D3DPOOL_MANAGED,
		&g_pVtxBuffEffect,
		NULL);

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffEffect->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntEffect = RESET_DATA; nCntEffect < MAX_EFFECT; nCntEffect++, pVtx += 4)
	{
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(-g_aEffect[nCntEffect].fSize, +g_aEffect[nCntEffect].fSize, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(+g_aEffect[nCntEffect].fSize, +g_aEffect[nCntEffect].fSize, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(-g_aEffect[nCntEffect].fSize, -g_aEffect[nCntEffect].fSize, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(+g_aEffect[nCntEffect].fSize, -g_aEffect[nCntEffect].fSize, 0.0f);

		// rhwの設定
		pVtx[0].nor = NORMAL;
		pVtx[1].nor = NORMAL;
		pVtx[2].nor = NORMAL;
		pVtx[3].nor = NORMAL;

		// 頂点カラーの設定
		pVtx[0].col = g_aEffect[nCntEffect].col;
		pVtx[1].col = g_aEffect[nCntEffect].col;
		pVtx[2].col = g_aEffect[nCntEffect].col;
		pVtx[3].col = g_aEffect[nCntEffect].col;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffEffect->Unlock();
}

//======================================================================================
// エフェクトの終了処理
//======================================================================================
void UninitEffect(void)
{
	// テクスチャの破棄
	for (int nCntTexture = RESET_DATA; nCntTexture < MAX_TEXTURE; nCntTexture++)
	{
		if (g_pTextureEffect[nCntTexture] != NULL)
		{
			g_pTextureEffect[nCntTexture]->Release();
			g_pTextureEffect[nCntTexture] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffEffect != NULL)
	{
		g_pVtxBuffEffect->Release();
		g_pVtxBuffEffect = NULL;
	}
}

//======================================================================================
// エフェクトの更新処理
//======================================================================================
void UpdateEffect(void)
{
	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffEffect->Lock(0, 0, (void**)&pVtx, 0);

	float fHeight = 0.0f;

	for (int nCntEffect = RESET_DATA; nCntEffect < MAX_EFFECT; nCntEffect++, pVtx += 4)
	{
		if (g_aEffect[nCntEffect].bUse == true)
		{
			switch (g_aEffect[nCntEffect].type)
			{
			case EFFECTTYPE_BULLET:	// 弾の軌跡
				g_aEffect[nCntEffect].fSize += SIZE_CAHNGE;
				g_aEffect[nCntEffect].col.a -= ALPHA_CHANGE;
				g_aEffect[nCntEffect].col.r += ALPHA_CHANGE;
				g_aEffect[nCntEffect].col.b -= ALPHA_CHANGE;
				g_aEffect[nCntEffect].pos += g_aEffect[nCntEffect].move;
				if (g_aEffect[nCntEffect].col.r >= 1.0f)
				{
					g_aEffect[nCntEffect].col.r = 1.0f;
				}
				if (g_aEffect[nCntEffect].col.b <= 0.0f)
				{
					g_aEffect[nCntEffect].col.b = 0.0f;
				}
				break;
			
			case EFFECTTYPE_EXPLOSION:	// 爆発(重力なし)
				g_aEffect[nCntEffect].fSize -= SIZE_CAHNGE;
				g_aEffect[nCntEffect].col.a -= ALPHA_CHANGE;
				g_aEffect[nCntEffect].pos += g_aEffect[nCntEffect].move;
				if (g_aEffect[nCntEffect].col.r >= 1.0f)
				{
					g_aEffect[nCntEffect].col.r = 1.0f;
				}
				if (g_aEffect[nCntEffect].col.b <= 0.0f)
				{
					g_aEffect[nCntEffect].col.b = 0.0f;
				}
				break;

			case EFFECTTYPE_GRAVITY:	// 爆発(重力あり)
				fHeight = DistanceShadow(&g_aEffect[nCntEffect].pos, DEFAULT, DEFAULT);
				g_aEffect[nCntEffect].fSize -= SIZE_CAHNGE;
				g_aEffect[nCntEffect].col.a -= ALPHA_CHANGE;
				g_aEffect[nCntEffect].pos += g_aEffect[nCntEffect].move;
				g_aEffect[nCntEffect].move.y -= GRAVITY;

				if (g_aEffect[nCntEffect].pos.y <= fHeight)
				{
					g_aEffect[nCntEffect].move.y *= -1;
				}
				break;

			case EFFECTTYPE_MOVING:	// 移動
				g_aEffect[nCntEffect].move.y += SMOKE;
				g_aEffect[nCntEffect].fSize -= SIZE_CAHNGE;
				g_aEffect[nCntEffect].col.a -= ALPHA_CHANGE;
				g_aEffect[nCntEffect].pos += g_aEffect[nCntEffect].move;
				break;

			case EFFECTTYPE_CLEAR:	// ゲームクリア
				fHeight = DistanceShadow(&g_aEffect[nCntEffect].pos, DEFAULT, DEFAULT);
				g_aEffect[nCntEffect].fSize -= SIZE_CAHNGE;
				g_aEffect[nCntEffect].col.a -= ALPHA_CHANGE;
				g_aEffect[nCntEffect].move.y -= GRAVITY;
				if (g_aEffect[nCntEffect].pos.y <= fHeight)
				{
					g_aEffect[nCntEffect].move.y *= -1;
				}
				g_aEffect[nCntEffect].pos += g_aEffect[nCntEffect].move;
				break;
			}

			// 使用状態の管理
			g_aEffect[nCntEffect].nLife--;
			if (g_aEffect[nCntEffect].fSize >= MAX_SIZE ||	// サイズが10を上回った場合
				g_aEffect[nCntEffect].col.a <= RESET_DATA ||	// 透明度が0を下回った場合
				g_aEffect[nCntEffect].nLife <= RESET_DATA)		// 寿命が尽きたとき
			{
				g_aEffect[nCntEffect].bUse = false;
			}

			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(-g_aEffect[nCntEffect].fSize, +g_aEffect[nCntEffect].fSize, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(+g_aEffect[nCntEffect].fSize, +g_aEffect[nCntEffect].fSize, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(-g_aEffect[nCntEffect].fSize, -g_aEffect[nCntEffect].fSize, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(+g_aEffect[nCntEffect].fSize, -g_aEffect[nCntEffect].fSize, 0.0f);

			// 頂点カラーの設定
			pVtx[0].col = g_aEffect[nCntEffect].col;
			pVtx[1].col = g_aEffect[nCntEffect].col;
			pVtx[2].col = g_aEffect[nCntEffect].col;
			pVtx[3].col = g_aEffect[nCntEffect].col;
		}
	}

	// 頂点バッファをアンロック
	g_pVtxBuffEffect->Unlock();
}

//======================================================================================
// エフェクトの描画処理
//======================================================================================
void DrawEffect(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxTrans;	// 計算用マトリックス
	D3DXMATRIX mtxView;		// ビューマトリックスの取得

	// Zテストを無効にする
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);	// Zテストの比較方法を変更(Zバッファの前後関係に関わらず描画する)
	pDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);		// Zバッファ更新の有効/無効の設定

	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// アルファブレンディングを加算合成に設定
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	for (int nCntEffect = RESET_DATA; nCntEffect < MAX_EFFECT; nCntEffect++)
	{
		if (g_aEffect[nCntEffect].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aEffect[nCntEffect].mtxWorld);

			// ビューマトリックスを取得する
			pDevice->GetTransform(D3DTS_VIEW, &mtxView);

			// ポリゴンをカメラに対して正面に向ける
			D3DXMatrixInverse(&g_aEffect[nCntEffect].mtxWorld, NULL, &mtxView);	// 逆行列を求める
			g_aEffect[nCntEffect].mtxWorld._41 = 0.0f;
			g_aEffect[nCntEffect].mtxWorld._42 = 0.0f;
			g_aEffect[nCntEffect].mtxWorld._43 = 0.0f;

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aEffect[nCntEffect].pos.x, g_aEffect[nCntEffect].pos.y, g_aEffect[nCntEffect].pos.z);
			D3DXMatrixMultiply(&g_aEffect[nCntEffect].mtxWorld, &g_aEffect[nCntEffect].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aEffect[nCntEffect].mtxWorld);

			// 頂点バッファをデータストリームに設定
			pDevice->SetStreamSource(0, g_pVtxBuffEffect, 0, sizeof(VERTEX_3D));

			// 頂点フォーマットの設定
			pDevice->SetFVF(FVF_VERTEX_3D);

			// テクスチャの設定
			pDevice->SetTexture(0, g_pTextureEffect[g_aEffect[nCntEffect].texture]);

			// ビルボードの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntEffect * 4, 2);
		}
	}

	// アルファブレンディングを元に戻す
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	// Zテストを有効にする
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	pDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);
}

//======================================================================================
// エフェクトの設定
//======================================================================================
void SetEffect(D3DXVECTOR3 pos, D3DXVECTOR3 move, D3DXCOLOR col, EFFECTTYPE type,float fRotY, int nLife, float fSize)
{
	for (int nCntEffect = RESET_DATA; nCntEffect < MAX_EFFECT; nCntEffect++)
	{
		if (g_aEffect[nCntEffect].bUse == false)
		{
			g_aEffect[nCntEffect].pos = pos;
			g_aEffect[nCntEffect].move = move;
			g_aEffect[nCntEffect].col = col;
			g_aEffect[nCntEffect].type = type;
			g_aEffect[nCntEffect].fRotY = fRotY;
			g_aEffect[nCntEffect].nLife = nLife;
			g_aEffect[nCntEffect].fSize = fSize;
			g_aEffect[nCntEffect].bUse = true;
			break;
		}
	}
}

//======================================================================================
// エフェクトの取得
//======================================================================================
Effect* GetEffect(void)
{
	return &g_aEffect[RESET_DATA];
}