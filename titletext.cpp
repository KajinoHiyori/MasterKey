//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[titletext.cpp]
//
//======================================================================================
#include "main.h"
#include "fade.h"
#include "titletext.h"
#include "input.h"
#include "ranking_num.h"
#include "color.h"

// タイトルUIの種類
typedef enum
{
	TITLETEXT_TYPE_LOGO = RESET_DATA,	// タイトルUI背景
	TITLETEXT_TYPE_ENTER,				// Enter
	TITLETEXT_TYPE_MAX
}TITLETEXT_TYPE;

// タイトルUI演出の管理
typedef enum
{
	TITLETEXT_MODE_NONE = 0,	// 通常
	TITLETEXT_MODE_WIDTH,		// 横長
	TITLETEXT_MODE_HEIGHT,		// 縦長
	TITLETEXT_MODE_BLINKING,	// 点滅
	TITLETEXT_MODE_BLINKING1,	// 高速点滅
	TITLETEXT_MODE_MAX
}TITLETEXT_MODE;

// タイトルUIの状態
typedef enum
{
	TITLETEXTSTATE_APPEAR = 0,	// ロゴ出現状態
	TITLETEXTSTATE_NORMAL,		// 通常状態
	TITLETEXTSTATE_START,		// チュートリアルへの遷移待機
	TITLETEXTSTATE_MAX
}TITLETEXTSTATE;

// タイトルUIの構造体
typedef struct
{
	TITLETEXT_TYPE type;	// 種類
	TITLETEXT_MODE mode;	// 演出
	D3DXVECTOR3 pos;		// 位置
	int nCounterState;		// 拡縮を管理
	float fWidth;			// 幅
	float fHeight;			// 高さ
	bool bDisp;				// 表示状態
}TitleText;

// マクロ定義
#define NUM_TITLETEXT		(TITLETEXT_TYPE_MAX)	// タイトルUIのレイヤー数
#define ADD_SIZE			(1.0f)		// 拡縮時の増加率を管理
#define SIZE_INTERVAL		(28)		// サイズの切り替え間隔	
#define BLINKING_INTERVAL	(3)			// 点滅の切り替え間隔
#define NEXT_FADE			(45)		// フェードまでの間隔
#define LOGO_WIDTH			(400.0f)	// 幅
#define LOGO_HEIGHT			(160.0f)	// 高さ	
#define LOGO_POS			(D3DXVECTOR3(450.0f, 200.0f, 0.0f))	// ロゴの位置
#define ENTER_WIDTH			(178.5f)	// 幅
#define ENTER_HEIGHT		(25.5f)	// 高さ	
#define ENTER_POS		(D3DXVECTOR3(1000.0f, 600.0f, 0.0f))	// Enterの位置

// テクスチャの読み込み
const char* c_apFilenameTitleTextText[NUM_TITLETEXT] =
{
	"data\\TEXTURE\\title_000.png",	// [TITLETEXT_TYPE_BG]
	"data\\TEXTURE\\title_001.png",	// [TITLETEXT_TYPE_ENTER]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureTitleText[NUM_TITLETEXT] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffTitleText = NULL; // 頂点バッファへのポインタ
TitleText g_aTitleText[NUM_TITLETEXT];	// 構造体
int g_nCounterState;	// 点滅間隔のカウント

//======================================================================================
// タイトルUIの初期化処理
//======================================================================================
void InitTitleText(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntTitleText = RESET_DATA; nCntTitleText < NUM_TITLETEXT; nCntTitleText++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameTitleTextText[nCntTitleText], &g_apTextureTitleText[nCntTitleText]);
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_TITLETEXT,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffTitleText,
		NULL);

	// 構造体の初期化
	for (int nCntTitleText = RESET_DATA; nCntTitleText < NUM_TITLETEXT; nCntTitleText++)
	{
		switch (nCntTitleText)
		{
		case TITLETEXT_TYPE_LOGO:	// ロゴ
			g_aTitleText[nCntTitleText].type = TITLETEXT_TYPE_LOGO;
			g_aTitleText[nCntTitleText].mode = TITLETEXT_MODE_WIDTH;
			g_aTitleText[nCntTitleText].pos = LOGO_POS;
			g_aTitleText[nCntTitleText].fWidth = LOGO_WIDTH;
			g_aTitleText[nCntTitleText].fHeight = LOGO_HEIGHT;
			g_aTitleText[nCntTitleText].bDisp = true;

			break;

		case TITLETEXT_TYPE_ENTER:	// Enter
			g_aTitleText[nCntTitleText].type = TITLETEXT_TYPE_ENTER;
			g_aTitleText[nCntTitleText].mode = TITLETEXT_MODE_BLINKING;
			g_aTitleText[nCntTitleText].pos = ENTER_POS;
			g_aTitleText[nCntTitleText].fWidth = ENTER_WIDTH;
			g_aTitleText[nCntTitleText].fHeight = ENTER_HEIGHT;
			g_aTitleText[nCntTitleText].bDisp = true;
			break;
		}
		g_aTitleText[nCntTitleText].nCounterState = RESET_DATA;
	}

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTitleText->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntTitleText = RESET_DATA; nCntTitleText < NUM_TITLETEXT; nCntTitleText++, pVtx += 4)
	{	
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x - g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y - g_aTitleText[nCntTitleText].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x + g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y - g_aTitleText[nCntTitleText].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x - g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y + g_aTitleText[nCntTitleText].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x + g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y + g_aTitleText[nCntTitleText].fHeight, 0.0f);	

		// 頂点カラーの設定
		pVtx[0].col = COLOR_WHITE;
		pVtx[1].col = COLOR_WHITE;
		pVtx[2].col = COLOR_WHITE;
		pVtx[3].col = COLOR_WHITE;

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
	g_pVtxBuffTitleText->Unlock();

	g_nCounterState = NEXT_FADE;
}

//======================================================================================
// タイトルUIの終了処理
//======================================================================================
void UninitTitleText(void)
{
	// テクスチャの破棄
	for (int nCntTitleText = RESET_DATA; nCntTitleText < NUM_TITLETEXT; nCntTitleText++)
	{
		if (g_apTextureTitleText[nCntTitleText] != NULL)
		{
			g_apTextureTitleText[nCntTitleText]->Release();
			g_apTextureTitleText[nCntTitleText] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffTitleText != NULL)
	{
		g_pVtxBuffTitleText->Release();
		g_pVtxBuffTitleText = NULL;
	}
}

//======================================================================================
// タイトルUIの更新処理
//======================================================================================
void UpdateTitleText(void)
{
	FADE fade = GetFade();

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTitleText->Lock(0, 0, (void**)&pVtx, 0);

	if ((GetKeyboardTrigger(DIK_RETURN) == true || GetJoypadTrigger(JOYKEY_A) == true || GetJoypadTrigger(JOYKEY_START) == true) && fade == FADE_NONE)
	{
		g_aTitleText[TITLETEXT_TYPE_ENTER].mode = TITLETEXT_MODE_BLINKING1;
	}

	for (int nCntTitleText = RESET_DATA; nCntTitleText < NUM_TITLETEXT; nCntTitleText++ , pVtx+= 4)
	{
		g_aTitleText[nCntTitleText].nCounterState++;
		switch (g_aTitleText[nCntTitleText].mode)
		{
		case TITLETEXT_MODE_NONE:	// 通常
			g_aTitleText[nCntTitleText].bDisp = true;
			break;

		case TITLETEXT_MODE_WIDTH:	// 横長
			g_aTitleText[nCntTitleText].fWidth += ADD_SIZE;
			g_aTitleText[nCntTitleText].fHeight -= ADD_SIZE;
			if (g_aTitleText[nCntTitleText].nCounterState >= SIZE_INTERVAL)
			{
				g_aTitleText[nCntTitleText].mode = TITLETEXT_MODE_HEIGHT;
				g_aTitleText[nCntTitleText].nCounterState = RESET_DATA;
			}
			break;

		case TITLETEXT_MODE_HEIGHT:	// 縦長
			g_aTitleText[nCntTitleText].fWidth -= ADD_SIZE;
			g_aTitleText[nCntTitleText].fHeight += ADD_SIZE;
			if (g_aTitleText[nCntTitleText].nCounterState >= SIZE_INTERVAL)
			{
				g_aTitleText[nCntTitleText].mode = TITLETEXT_MODE_WIDTH;
				g_aTitleText[nCntTitleText].nCounterState = RESET_DATA;
			}
			break;

		case TITLETEXT_MODE_BLINKING:	// 点滅
			if (g_aTitleText[nCntTitleText].nCounterState >= SIZE_INTERVAL)
			{
				g_aTitleText[nCntTitleText].bDisp = g_aTitleText[nCntTitleText].bDisp ^ XOR_ONE;
				g_aTitleText[nCntTitleText].nCounterState = RESET_DATA;
			}
			break;

		case TITLETEXT_MODE_BLINKING1:	// 高速点滅
			pVtx[0].col = COLOR_ORANGE;
			pVtx[1].col = COLOR_ORANGE;
			pVtx[2].col = COLOR_ORANGE;
			pVtx[3].col = COLOR_ORANGE;
			g_nCounterState--;
			if (fade == FADE_NONE && g_nCounterState < RESET_DATA)
			{
				g_aTitleText[nCntTitleText].mode = TITLETEXT_MODE_NONE;
				SetFade(MODE_TUTORIAL);
			}
			if (g_aTitleText[nCntTitleText].nCounterState >= BLINKING_INTERVAL)
			{
				g_aTitleText[nCntTitleText].bDisp = g_aTitleText[nCntTitleText].bDisp ^ XOR_ONE;
				g_aTitleText[nCntTitleText].nCounterState = RESET_DATA;
			}
			break;
		}

		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x - g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y - g_aTitleText[nCntTitleText].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x + g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y - g_aTitleText[nCntTitleText].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x - g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y + g_aTitleText[nCntTitleText].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aTitleText[nCntTitleText].pos.x + g_aTitleText[nCntTitleText].fWidth, g_aTitleText[nCntTitleText].pos.y + g_aTitleText[nCntTitleText].fHeight, 0.0f);

	}
	// 頂点バッファをアンロック
	g_pVtxBuffTitleText->Unlock();
}

//======================================================================================
// タイトルUIの描画処理
//======================================================================================
void DrawTitleText(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffTitleText, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntTitleText = RESET_DATA; nCntTitleText < NUM_TITLETEXT; nCntTitleText++)
	{
		if (g_aTitleText[nCntTitleText].bDisp == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureTitleText[nCntTitleText]);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntTitleText * 4, 2);
		}
	}
}
