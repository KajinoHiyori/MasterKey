//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[ranking_txt.cpp]
//
//======================================================================================
#include "main.h"
#include "ranking_txt.h"
#include "ranking_num.h"
#include "color.h"

// ランキングのテキストの種類
typedef enum
{
	RANKTXT_TYPE_MAIN,		// メイン
	RANKTXT_TYPE_FIRST,		// 1st
	RANKTXT_TYPE_SECOND,	// 2nd
	RANKTXT_TYPE_THIRD,		// 3rd
	RANKTXT_TYPE_FOURTH,	// 4th
	RANKTXT_TYPE_FIFTH,		// 5th
	RANKTXT_TYPE_YOURS,		// 今回のスコア
	RANKTXT_TYPE_MAX
}RANKTXT_TYPE;

// タイトル演出の管理
typedef enum
{
	RANKTXTMODE_NONE = 0,	// 通常
	RANKTXTMODE_WIDTH,		// 横長
	RANKTXTMODE_HEIGHT,		// 縦長
	RANKTXTMODE_MAX
}RANKTXTMODE;

// ランキングのテキストの構造体
typedef struct
{
	D3DXVECTOR3 pos;	// 位置
	RANKTXT_TYPE type;	// 種類
	RANKTXTMODE mode;	// 演出
	float fWidth;		// 幅
	float fHeight;		// 高さ
	int nCounterAnim;	// アニメーションカウンター
}RankTxt;

// マクロ定義
#define NUM_RANKTXT		(RANKTXT_TYPE_MAX)			// レイヤー数
#define NUM_SIZE		(40)		// 数字のサイズ
#define MAIN_ABOVE		(30.0f)		// メインの上端
#define MAIN_BELOW		(90.0f)		// メインの下端
#define MAIN_LEFT		(200.0f)	// メインの左端
#define MAIN_RIGHT		(550.0f)	// メインの右端
#define RANKTXT_LEFT	(50.0f)		// ランキングの左端
#define RANKTXT_RIGHT	(250.0f)	// ランキングの右端
#define SWICHING		(15)		// 拡縮の切り替え間隔
#define ADD_WIDTH		(0.25f)		// サイズ変更の拡縮
#define ADD_HEIGHT		(0.25f)		// サイズ変更
#define DIS_WIDTH		(-0.25f)	// サイズ変更の拡縮
#define DIS_HEIGHT		(-0.25f)	// サイズ変更
#define BG_WIDTH		(640.0f)	// 背景の幅
#define BG_HEIGHT		(360.0f)	// 背景の高さ
#define BG_POS			(D3DXVECTOR3(640.0f, 360.0f, 0.0f))	// 位置
#define SIZE_SWITCH		(20)

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureRankTxt[NUM_RANKTXT] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffRankTxt = NULL; // 頂点バッファへのポインタ
RankTxt g_aRankTxt[NUM_RANKTXT];

// テクスチャの読み込み
const char* c_apFilenameRankTxt[NUM_RANKTXT] =
{
	 "data\\TEXTURE\\ranking_txt000.png",	// メイン
	 "data\\TEXTURE\\ranking_txt001.png",	// 1st
	 "data\\TEXTURE\\ranking_txt002.png",	// 2nd
	 "data\\TEXTURE\\ranking_txt003.png",	// 3rd
	 "data\\TEXTURE\\ranking_txt004.png",	// 4th
	 "data\\TEXTURE\\ranking_txt005.png",	// 5th
	 "data\\TEXTURE\\ranking_txt006.png",	// 今回のスコア
};

//======================================================================================
// ランキングのテキストの初期化処理
//======================================================================================
void InitRankingTxt(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntRankTxt = RESET_DATA; nCntRankTxt < NUM_RANKTXT; nCntRankTxt++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameRankTxt[nCntRankTxt], &g_apTextureRankTxt[nCntRankTxt]);
	}

	// 初期化
	for (int nCntRankTxt = RESET_DATA; nCntRankTxt < NUM_RANKTXT; nCntRankTxt++)
	{
		g_aRankTxt[nCntRankTxt].mode = RANKTXTMODE_NONE;
		g_aRankTxt[nCntRankTxt].fWidth = BG_WIDTH;
		g_aRankTxt[nCntRankTxt].fHeight = BG_HEIGHT;
		g_aRankTxt[nCntRankTxt].nCounterAnim = 0;
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_RANKTXT,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffRankTxt,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffRankTxt->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntRankTxt = RESET_DATA; nCntRankTxt < NUM_RANKTXT; nCntRankTxt++, pVtx += 4)
	{
		switch (nCntRankTxt)
		{
		case RANKTXT_TYPE_MAIN:	// メイン
			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(MAIN_LEFT, MAIN_ABOVE, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(MAIN_RIGHT, MAIN_ABOVE, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(MAIN_LEFT, MAIN_BELOW, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(MAIN_RIGHT, MAIN_BELOW, 0.0f);

			// 色の設定
			pVtx[0].col = COLOR_RED;
			pVtx[1].col = COLOR_RED;
			pVtx[2].col = COLOR_ORANGE;
			pVtx[3].col = COLOR_ORANGE;
			break;

		default:	// ランキング
			// 頂点座標の設定
			pVtx[0].pos = D3DXVECTOR3(RANKTXT_LEFT, RANKING_ABOVE + (nCntRankTxt - 1) * RANKING_SPACE, 0.0f);
			pVtx[1].pos = D3DXVECTOR3(RANKTXT_RIGHT, RANKING_ABOVE + (nCntRankTxt - 1) * RANKING_SPACE, 0.0f);
			pVtx[2].pos = D3DXVECTOR3(RANKTXT_LEFT,	RANKING_ABOVE + (nCntRankTxt - 1) * RANKING_SPACE + NUM_SIZE, 0.0f);
			pVtx[3].pos = D3DXVECTOR3(RANKTXT_RIGHT, RANKING_ABOVE + (nCntRankTxt - 1) * RANKING_SPACE + NUM_SIZE , 0.0f);
			// 色の設定
			pVtx[0].col = COLOR_STAR;
			pVtx[1].col = COLOR_STAR;
			pVtx[2].col = COLOR_CYAN;
			pVtx[3].col = COLOR_CYAN;
			break;
		}

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffRankTxt->Unlock();
}

//======================================================================================
// ランキングのテキストの終了処理
//======================================================================================
void UninitRankingTxt(void)
{
	// テクスチャの破棄
	for (int nCntRankTxt = RESET_DATA; nCntRankTxt < NUM_RANKTXT; nCntRankTxt++)
	{
		if (g_apTextureRankTxt[nCntRankTxt] != NULL)
		{
			g_apTextureRankTxt[nCntRankTxt]->Release();
			g_apTextureRankTxt[nCntRankTxt] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffRankTxt != NULL)
	{
		g_pVtxBuffRankTxt->Release();
		g_pVtxBuffRankTxt = NULL;
	}
}

//======================================================================================
// ランキングのテキストの更新処理
//======================================================================================
void UpdateRankingTxt(void)
{
	
}

//======================================================================================
// ランキングのテキストの描画処理
//======================================================================================
void DrawRankingTxt(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffRankTxt, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntRankingTxt = RESET_DATA; nCntRankingTxt < NUM_RANKTXT; nCntRankingTxt++)
	{
		// テクスチャの設定
		pDevice->SetTexture(0, g_apTextureRankTxt[nCntRankingTxt]);

		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntRankingTxt * 4, 2);
	}
}
