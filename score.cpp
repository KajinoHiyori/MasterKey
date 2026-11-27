//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[score.cpp]
// 
//======================================================================================
#include "main.h"
#include "score.h"
#include "ranking_num.h"
#include "color.h"

// マクロ定義
#define NUM_PLACE	(8)		// スコアの最大数
#define POS_SCORE	(D3DXVECTOR3(950.0f, SCORE_ABOVE, 0.0f))	// スコアの表示位置
#define MAX_SCORE	(99999999)
#define SCORE_ABOVE	(35.0f)						// スコアの上端
#define NUM_SIZE	(40)						// 数字のサイズ
#define SCORE_BELOW	(SCORE_ABOVE + NUM_SIZE)	// スコアの下端

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureScore = NULL;
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffScore = NULL;
D3DXVECTOR3 g_posScore;	// スコアの位置
int g_nScore;			// スコアの値

//======================================================================================
// スコアの初期化処理
//======================================================================================
void InitScore(void)
{
	LPDIRECT3DDEVICE9 pDevice;

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\number.png",	 &g_pTextureScore);
	
	g_posScore = POS_SCORE;
	g_nScore = RESET_DATA;
	
	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_PLACE,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffScore,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffScore->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntScore = RESET_DATA; nCntScore < NUM_PLACE; nCntScore++)
	{
		// 位置の設定
		pVtx[0].pos.x = g_posScore.x + nCntScore * NUM_SIZE;
		pVtx[0].pos.y = g_posScore.y;
		pVtx[0].pos.z = g_posScore.z;
		pVtx[1].pos.x = g_posScore.x + nCntScore * NUM_SIZE + NUM_SIZE;
		pVtx[1].pos.y = g_posScore.y;
		pVtx[1].pos.z = g_posScore.z;
		pVtx[2].pos.x = g_posScore.x + nCntScore * NUM_SIZE;
		pVtx[2].pos.y = g_posScore.y + NUM_SIZE;
		pVtx[2].pos.z = g_posScore.z;
		pVtx[3].pos.x = g_posScore.x + nCntScore * NUM_SIZE + NUM_SIZE;
		pVtx[3].pos.y = g_posScore.y + NUM_SIZE;
		pVtx[3].pos.z = g_posScore.z;

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// 色の設定
		pVtx[0].col = COLOR_YELLOW;
		pVtx[1].col = COLOR_ORANGE;
		pVtx[2].col = COLOR_YELLOW;
		pVtx[3].col = COLOR_ORANGE;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(0.1f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(0.1f, 1.0f);

		pVtx += 4;
	}
	// 頂点バッファをアンロック
	g_pVtxBuffScore->Unlock();
}

//======================================================================================
// スコアの終了処理
//======================================================================================
void UninitScore(void)
{
	// テクスチャの破棄
	if (g_pTextureScore != NULL)
	{
		g_pTextureScore->Release();
		g_pTextureScore = NULL;
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffScore != NULL)
	{
		g_pVtxBuffScore->Release();
		g_pVtxBuffScore = NULL;
	}
}

//======================================================================================
// スコアの更新処理
//======================================================================================
void UpdateScore(void)
{

}

//======================================================================================
// スコアの描画処理
//======================================================================================
void DrawScore(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffScore, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);
	// テクスチャの設定
	pDevice->SetTexture(0, g_pTextureScore);

	for (int nCntScore = 0; nCntScore < NUM_PLACE; nCntScore++)
	{ 
		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntScore * 4, 2);
	}
}

//======================================================================================
// スコアの設定処理
//======================================================================================
void SetScore(int nScore)
{
	int aTexU[NUM_PLACE];	// 各桁の数値を格納
	int nCntScore;

	g_nScore = nScore;
	// カンストしたら加算を停止する
	if (g_nScore >= 99999999)
	{
		g_nScore = 99999999;
	}
	aTexU[0] = g_nScore % 100000000 / 10000000;
	aTexU[1] = g_nScore % 10000000 / 1000000;
	aTexU[2] = g_nScore % 1000000 / 100000;
	aTexU[3] = g_nScore % 100000 / 10000;
	aTexU[4] = g_nScore % 10000 / 1000;
	aTexU[5] = g_nScore % 1000 / 100;
	aTexU[6] = g_nScore % 100 / 10;
	aTexU[7] = g_nScore % 10 / 1;

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffScore->Lock(0, 0, (void**)&pVtx, 0);
	for (nCntScore = RESET_DATA; nCntScore < NUM_PLACE; nCntScore++, pVtx += 4)
	{
		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f + 0.1f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f + 0.1f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffScore->Unlock();
}

//======================================================================================
// スコアの加算処理
//======================================================================================
void AddScore(int nValue)
{
	int aTexU[NUM_PLACE];	// 各桁の数値を格納
	int nCntScore;
	
	g_nScore += nValue;

	// カンストしたら加算を停止する
	if (g_nScore >= MAX_SCORE)
	{
		g_nScore = MAX_SCORE;
	}
	else if (g_nScore <= RESET_DATA)
	{
		g_nScore = RESET_DATA;
	}

	aTexU[0] = g_nScore % 100000000 / 10000000;
	aTexU[1] = g_nScore % 10000000 / 1000000;
	aTexU[2] = g_nScore % 1000000 / 100000;
	aTexU[3] = g_nScore % 100000 / 10000;
	aTexU[4] = g_nScore % 10000 / 1000;
	aTexU[5] = g_nScore % 1000 / 100;
	aTexU[6] = g_nScore % 100 / 10;
	aTexU[7] = g_nScore % 10 / 1;

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffScore->Lock(0, 0, (void**)&pVtx, 0);
	for (nCntScore = RESET_DATA; nCntScore < NUM_PLACE; nCntScore++, pVtx += 4)
	{
		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f + 0.1f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f + 0.1f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffScore->Unlock();

	// スコアをランキングに渡す
	GetScore(g_nScore);
}

//======================================================================================
// スコアのリセット
//======================================================================================
void ResetScore(void)
{
	g_nScore = RESET_DATA;

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffScore->Lock(0, 0, (void**)&pVtx, 0);
	for (int nCntScore = RESET_DATA; nCntScore < NUM_PLACE; nCntScore++, pVtx += 4)
	{
		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(0.1f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(0.1f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffScore->Unlock();
}
