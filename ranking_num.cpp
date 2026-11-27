//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[ranking.cpp]
// 
//======================================================================================
#include "main.h"
#include "ranking_num.h"
#include "color.h"

// マクロ定義
#define NUM_SIZE		(40)	// 数字のサイズ
#define NUM_RANKING		(5)		// ランキングに保存されている個数
#define DISP_RANKING	(6)		// ランキング画面に表示される個数
#define SCORE_DIGIT		(8)		// ランキングの桁数
#define USING_NUM		(48)	// 画面に表示されている数字の数
#define RESULT_FILE		"data\\TEXT\\ranking.bin"	// ランキングデータの出力先

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureRanking = NULL;
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffRanking = NULL;
D3DXVECTOR3 g_posRanking;			// ランキングの位置
int g_aScore[DISP_RANKING];			// ソート対象のデータ
int g_playerScore;					// プレイヤーのスコア

//======================================================================================
// ランキングの初期化処理
//======================================================================================
void InitRankingNum(void)
{
	LPDIRECT3DDEVICE9 pDevice;

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\number.png", &g_pTextureRanking);

	// ランキングの位置を固定
	g_posRanking = D3DXVECTOR3(RANKING_LEFT, RANKING_ABOVE, 0.0f);

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * USING_NUM,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffRanking,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffRanking->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntRanking0 = RESET_DATA; nCntRanking0 < DISP_RANKING; nCntRanking0++)
	{
		for (int nCntRanking = RESET_DATA; nCntRanking < SCORE_DIGIT; nCntRanking++, pVtx += 4)
		{
			// 位置の設定
			pVtx[0].pos.x = g_posRanking.x + nCntRanking * NUM_SIZE;
			pVtx[0].pos.y = g_posRanking.y + nCntRanking0 * RANKING_SPACE;
			pVtx[0].pos.z = g_posRanking.z;
			pVtx[1].pos.x = g_posRanking.x + nCntRanking * NUM_SIZE + NUM_SIZE;
			pVtx[1].pos.y = g_posRanking.y + nCntRanking0 * RANKING_SPACE;
			pVtx[1].pos.z = g_posRanking.z;
			pVtx[2].pos.x = g_posRanking.x + nCntRanking * NUM_SIZE;
			pVtx[2].pos.y = g_posRanking.y + nCntRanking0 * RANKING_SPACE + NUM_SIZE;
			pVtx[2].pos.z = g_posRanking.z;
			pVtx[3].pos.x = g_posRanking.x + nCntRanking * NUM_SIZE + NUM_SIZE;
			pVtx[3].pos.y = g_posRanking.y + nCntRanking0 * RANKING_SPACE + NUM_SIZE;
			pVtx[3].pos.z = g_posRanking.z;

			// rhwの設定
			pVtx[0].rhw = 1.0f;
			pVtx[1].rhw = 1.0f;
			pVtx[2].rhw = 1.0f;
			pVtx[3].rhw = 1.0f;

			// 色の設定
			pVtx[0].col = COLOR_YELLOW;
			pVtx[1].col = COLOR_YELLOW;
			pVtx[2].col = COLOR_YELLOW;
			pVtx[3].col = COLOR_YELLOW;

			// テクスチャ座標の設定
			pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
			pVtx[1].tex = D3DXVECTOR2(0.1f, 0.0f);
			pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
			pVtx[3].tex = D3DXVECTOR2(0.1f, 1.0f);
		}
	}
	// 頂点バッファをアンロック
	g_pVtxBuffRanking->Unlock();

	// 上位ランキングを外部ファイルから読み込む
	LoadFile();

	// スコアを並び換える
	SortScore();

	// ランキングをセットする
	SetRankingNum();
}

//======================================================================================
// ランキングの終了処理
//======================================================================================
void UnInitRankingNum(void)
{
	// テクスチャの破棄
	if (g_pTextureRanking != NULL)
	{
		g_pTextureRanking->Release();
		g_pTextureRanking = NULL;
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffRanking != NULL)
	{
		g_pVtxBuffRanking->Release();
		g_pVtxBuffRanking = NULL;
	}
}

//======================================================================================
// ランキングの更新処理
//======================================================================================
void UpdateRankingNum(void)
{
	
}

//======================================================================================
// ランキングの描画処理
//======================================================================================
void DrawRankingNum(void)
{
	int nCntRanking;

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffRanking, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);
	// テクスチャの設定
	pDevice->SetTexture(0, g_pTextureRanking);

	for (nCntRanking = 0; nCntRanking < USING_NUM; nCntRanking++)
	{
		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntRanking * 4, 2);
	}
}

//======================================================================================
// ランキングの表示準備
//======================================================================================
void SetRankingNum(void)
{
	int aTexU[USING_NUM];	// 各桁の数値を格納

	// 各桁ごとの数値を抽出
	for (int nCntRanking = RESET_DATA; nCntRanking < DISP_RANKING; nCntRanking++)
	{
		aTexU[nCntRanking * SCORE_DIGIT]		= g_aScore[nCntRanking] % 100000000 / 10000000;
		aTexU[nCntRanking * SCORE_DIGIT + 1]	= g_aScore[nCntRanking] % 10000000 / 1000000;
		aTexU[nCntRanking * SCORE_DIGIT + 2]	= g_aScore[nCntRanking] % 1000000 / 100000;
		aTexU[nCntRanking * SCORE_DIGIT + 3]	= g_aScore[nCntRanking] % 100000 / 10000;
		aTexU[nCntRanking * SCORE_DIGIT + 4]	= g_aScore[nCntRanking] % 10000 / 1000;
		aTexU[nCntRanking * SCORE_DIGIT + 5]	= g_aScore[nCntRanking] % 1000 / 100;
		aTexU[nCntRanking * SCORE_DIGIT + 6]	= g_aScore[nCntRanking] % 100 / 10;
		aTexU[nCntRanking * SCORE_DIGIT + 7]	= g_aScore[nCntRanking] % 10 / 1;
	}

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffRanking->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntScore = RESET_DATA; nCntScore < USING_NUM; nCntScore++, pVtx += 4)
	{
		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f + 0.1f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(aTexU[nCntScore] * 0.1f + 0.1f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffRanking->Unlock();

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffRanking->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntScore = RESET_DATA; nCntScore < DISP_RANKING; nCntScore++)
	{
		if (g_aScore[nCntScore] == g_playerScore)	// プレイヤーのスコアと同じ場合は色を暖色系にする
		{
			for (int nCntScore = RESET_DATA; nCntScore < SCORE_DIGIT; nCntScore++, pVtx += 4)
			{
				pVtx[0].col = COLOR_YELLOW;
				pVtx[1].col = COLOR_YELLOW;
				pVtx[2].col = COLOR_ORANGE;
				pVtx[3].col = COLOR_ORANGE;
			}
		}
		else
		{
			for (int nCntScore = RESET_DATA; nCntScore < SCORE_DIGIT; nCntScore++, pVtx += 4)
			{
				pVtx[0].col = COLOR_CYAN;
				pVtx[1].col = COLOR_CYAN;
				pVtx[2].col = COLOR_GREEN;
				pVtx[3].col = COLOR_GREEN;
			}
		}
	}

	// 頂点バッファをアンロック
	g_pVtxBuffRanking->Unlock();
}

//======================================================================================
// 今回のランキングの獲得
//======================================================================================
void GetScore(int nScore)
{
	g_aScore[DISP_RANKING - 1] = nScore;
	g_playerScore = nScore;
}

//======================================================================================
// 上位ランキングを外部ファイルに保存する
//======================================================================================
void SaveFile(void)
{
	FILE* pFile;
	// ファイルを開く
	pFile = fopen(RESULT_FILE, "wb");

	if (pFile != NULL)
	{ // ファイルが開けた場合
		// 外部ファイルに情報を書き出す
		fwrite(&g_aScore[RESET_DATA], sizeof(int), NUM_RANKING, pFile);
		fclose(pFile);
	}
}

//======================================================================================
// 上位ランキングを外部ファイルから読み込む
//======================================================================================
void LoadFile(void)
{
	FILE* pFile;
	// ファイルを開く
	pFile = fopen(RESULT_FILE, "rb");
	if (pFile != NULL)
	{ // ファイルが開けた場合
		// 外部ファイルから読み込む
		fread(&g_aScore[RESET_DATA], sizeof(int), NUM_RANKING, pFile);
		fclose(pFile);
	}
	else
	{
		for (int nCntRanking = RESET_DATA; nCntRanking < NUM_RANKING; nCntRanking++)
		{
			g_aScore[nCntRanking] = 0;
		}
	}
}

//======================================================================================
// スコアを並び換える
//======================================================================================
void SortScore(void)
{
	int nSub = RESET_DATA; // 判定用仮代入

	for (int nCount = RESET_DATA; nCount < DISP_RANKING; nCount++)
	{
		for (int nCount1 = RESET_DATA; nCount1 < DISP_RANKING; nCount1++)
		{
			if (g_aScore[nCount] > g_aScore[nCount1])
			{ // 先頭要素が判定中の要素より大きい場合、入れ替える
				nSub = g_aScore[nCount];				// 仮代入に先頭要素を代入
				g_aScore[nCount] = g_aScore[nCount1];	// 判定した数字を先頭要素に代入する
				g_aScore[nCount1] = nSub;				// 数値を戻す
			}
		}
	}
	g_aScore[DISP_RANKING - 1] = g_playerScore;

	// データのセーブ
	SaveFile();
}