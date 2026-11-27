//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[gameui.cpp]
//
//======================================================================================
#include "main.h"
#include "gameui.h"
#include "player.h"
#include "color.h"

// UIの種類
typedef enum
{
	GAMEUI_TYPE_KEY = 0,	// key
	GAMEUI_TYPE_REDKEY,		// redkey
	GAMEUI_TYPE_GREENKEY,	// greenkey
	GAMEUI_TYPE_CYANKEY,	// cyankey
	GAMEUI_TYPE_TIME,		// time
	GAMEUI_TYPE_SCORE,		// score
	GAMEUI_TYPE_START,		// start
	GAMEUI_TYPE_MAX
}GAMEUI_TYPE;

// UI演出の管理
typedef enum
{
	GAMEUI_MODE_NONE = 0,	// 通常
	GAMEUI_MODE_WIDTH,		// 横長
	GAMEUI_MODE_HEIGHT,		// 縦長
	GAMEUI_MODE_BLINKING,	// 点滅
	GAMEUI_MODE_BLINKING1,	// 高速点滅
	GAMEUI_MODE_MAX
}GAMEUI_MODE;

// UIの状態
typedef enum
{
	GAMEUISTATE_APPEAR = 0,	// ロゴ出現状態
	GAMEUISTATE_NORMAL,		// 通常状態
	GAMEUISTATE_START,		// チュートリアルへの遷移待機
	GAMEUISTATE_MAX
}GAMEUISTATE;

// UIの構造体
typedef struct
{
	GAMEUI_TYPE type;	// 種類
	GAMEUI_MODE mode;	// 演出
	D3DXVECTOR3 pos;		// 位置
	int nCounterState;		// 拡縮を管理
	float fWidth;			// 幅
	float fHeight;			// 高さ
	bool bDisp;				// 表示状態
}GameUI;

// マクロ定義
#define NUM_GAMEUI			(GAMEUI_TYPE_MAX)	// UIのレイヤー数
#define ADD_SIZE			(1.0f)				// 拡縮時の増加率を管理
#define SIZE_INTERVAL		(28)				// サイズの切り替え間隔	
#define BLINKING_INTERVAL	(3)					// 点滅の切り替え間隔
#define NEXT_FADE			(45)				// フェードまでの間隔
#define KEY_WIDTH			(60.0f)								// key[text]の幅
#define KEY_HEIGHT			(20.0f)								// key[text]の高さ	
#define KEY_POS				(D3DXVECTOR3(100.0f, 52.5f, 0.0f))	// key[text]の位置
#define TIME_WIDTH			(80.0f)								// timeの幅
#define TIME_HEIGHT			(20.0f)								// timeの高さ	
#define TIME_POS			(D3DXVECTOR3(500.0f, 52.5f, 0.0f))	// timeの位置
#define SCORE_WIDTH			(100.0f)							// scoreの幅
#define SCORE_HEIGHT		(20.0f)								// scoreの高さ	
#define SCORE_POS			(D3DXVECTOR3(850.0f, 52.5f, 0.0f))	// scoreの位置
#define BOOLKEY_WIDTH		(20.0f)								// key[bool]の幅
#define BOOLKEY_HEIGHT		(20.0f)								// key[bool]の高さ
#define RED_POS				(D3DXVECTOR3(200.0f, 52.5f, 0.0f))	// redkeyの位置
#define GREEN_POS			(D3DXVECTOR3(250.0f, 52.5f, 0.0f))	// greenkeyの位置
#define CYAN_POS			(D3DXVECTOR3(300.0f, 52.5f, 0.0f))	// cyankeyの位置
#define TUTORIAL_WIDTH		(560.0f)							// tutorialの幅
#define TUTORIAL_HEIGHT		(61.0f)								// tutorialの高さ
#define TUTORIAL_POS		(D3DXVECTOR3(640.0f, 600.0f, 0.0f))	// tutorialの位置
#define START_WIDTH			(152.0f)								// startの幅
#define START_HEIGHT		(72.5f)								// startの高さ	
#define START_POS			(D3DXVECTOR3(1050.0f, 625.0f, 0.0f))	// startの位置

// テクスチャの読み込み
const char* c_apFilenameGameUIText[NUM_GAMEUI] =
{
	"data\\TEXTURE\\UI_000.png",	// [GAMEUI_TYPE_KEY]
	"data\\TEXTURE\\UI_001.png",	// [GAMEUI_TYPE_REDKEY]
	"data\\TEXTURE\\UI_002.png",	// [GAMEUI_TYPE_GREENKEY]
	"data\\TEXTURE\\UI_003.png",	// [GAMEUI_TYPE_CYANKEY]
	"data\\TEXTURE\\UI_004.png",	// [GAMEUI_TYPE_TIME]
	"data\\TEXTURE\\UI_005.png",	// [GAMEUI_TYPE_SCORE]
	"data\\TEXTURE\\UI_006.png",	// [GAMEUI_TYPE_SCORE]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureGameUI[NUM_GAMEUI] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffGameUI = NULL; // 頂点バッファへのポインタ
GameUI g_aGameUI[NUM_GAMEUI];	// 構造体

//======================================================================================
// UIの初期化処理
//======================================================================================
void InitGameUI(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();
	MODE mode = GetMode();

	// テクスチャの読み込み
	for (int nCntGameUI = RESET_DATA; nCntGameUI < NUM_GAMEUI; nCntGameUI++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameGameUIText[nCntGameUI], &g_apTextureGameUI[nCntGameUI]);
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_GAMEUI,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffGameUI,
		NULL);

	// 構造体の初期化
	for (int nCntGameUI = RESET_DATA; nCntGameUI < NUM_GAMEUI; nCntGameUI++)
	{
		switch (nCntGameUI)
		{
		case GAMEUI_TYPE_KEY:	// key
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_KEY;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = KEY_POS;
			g_aGameUI[nCntGameUI].fWidth = KEY_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = KEY_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = true;
			break;

		case GAMEUI_TYPE_REDKEY:	// redkey
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_REDKEY;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = RED_POS;
			g_aGameUI[nCntGameUI].fWidth = BOOLKEY_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = BOOLKEY_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = false;
			break;

		case GAMEUI_TYPE_GREENKEY:	// greenkey
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_GREENKEY;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = GREEN_POS;
			g_aGameUI[nCntGameUI].fWidth = BOOLKEY_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = BOOLKEY_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = false;
			break;

		case GAMEUI_TYPE_CYANKEY:	// cyankey
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_CYANKEY;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = CYAN_POS;
			g_aGameUI[nCntGameUI].fWidth = BOOLKEY_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = BOOLKEY_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = false;
			break;

		case GAMEUI_TYPE_TIME:	// time
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_TIME;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = TIME_POS;
			g_aGameUI[nCntGameUI].fWidth = TIME_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = TIME_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = true;
			break;

		case GAMEUI_TYPE_SCORE:	// score
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_SCORE;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = SCORE_POS;
			g_aGameUI[nCntGameUI].fWidth = SCORE_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = SCORE_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = true;
			break;

		case GAMEUI_TYPE_START:	// start
			g_aGameUI[nCntGameUI].type = GAMEUI_TYPE_START;
			g_aGameUI[nCntGameUI].mode = GAMEUI_MODE_NONE;
			g_aGameUI[nCntGameUI].pos = START_POS;
			g_aGameUI[nCntGameUI].fWidth = START_WIDTH;
			g_aGameUI[nCntGameUI].fHeight = START_HEIGHT;
			g_aGameUI[nCntGameUI].bDisp = false;
			break;
		}
		
		// 状態管理カウンターを初期化
		g_aGameUI[nCntGameUI].nCounterState = RESET_DATA;
	}

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffGameUI->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntGameUI = RESET_DATA; nCntGameUI < NUM_GAMEUI; nCntGameUI++, pVtx += 4)
	{	
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(g_aGameUI[nCntGameUI].pos.x - g_aGameUI[nCntGameUI].fWidth, g_aGameUI[nCntGameUI].pos.y - g_aGameUI[nCntGameUI].fHeight, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(g_aGameUI[nCntGameUI].pos.x + g_aGameUI[nCntGameUI].fWidth, g_aGameUI[nCntGameUI].pos.y - g_aGameUI[nCntGameUI].fHeight, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(g_aGameUI[nCntGameUI].pos.x - g_aGameUI[nCntGameUI].fWidth, g_aGameUI[nCntGameUI].pos.y + g_aGameUI[nCntGameUI].fHeight, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(g_aGameUI[nCntGameUI].pos.x + g_aGameUI[nCntGameUI].fWidth, g_aGameUI[nCntGameUI].pos.y + g_aGameUI[nCntGameUI].fHeight, 0.0f);	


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
	g_pVtxBuffGameUI->Unlock();
}

//======================================================================================
// UIの終了処理
//======================================================================================
void UninitGameUI(void)
{
	// テクスチャの破棄
	for (int nCntGameUI = RESET_DATA; nCntGameUI < NUM_GAMEUI; nCntGameUI++)
	{
		if (g_apTextureGameUI[nCntGameUI] != NULL)
		{
			g_apTextureGameUI[nCntGameUI]->Release();
			g_apTextureGameUI[nCntGameUI] = NULL;
		}
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffGameUI != NULL)
	{
		g_pVtxBuffGameUI->Release();
		g_pVtxBuffGameUI = NULL;
	}
}

//======================================================================================
// UIの更新処理
//======================================================================================
void UpdateGameUI(void)
{
	Player* pPlayer = GetPlayer();
	MODE mode = GetMode();

	// チュートリアルなら点滅を管理
	if (mode == MODE_TUTORIAL)
	{
		g_aGameUI[GAMEUI_TYPE_START].bDisp = true;
	}

	// プレイヤーのカギの取得状態に応じて表示切替
	if (pPlayer->bRedKey == true)
	{
		g_aGameUI[GAMEUI_TYPE_REDKEY].bDisp = true;
	}
	if (pPlayer->bGreenKey == true)
	{
		g_aGameUI[GAMEUI_TYPE_GREENKEY].bDisp = true;
	}
	if (pPlayer->bCyanKey == true)
	{
		g_aGameUI[GAMEUI_TYPE_CYANKEY].bDisp = true;
	}
}

//======================================================================================
// UIの描画処理
//======================================================================================
void DrawGameUI(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffGameUI, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);

	for (int nCntGameUI = RESET_DATA; nCntGameUI < NUM_GAMEUI; nCntGameUI++)
	{
		if (g_aGameUI[nCntGameUI].bDisp == true)
		{
			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureGameUI[nCntGameUI]);
			// ポリゴンの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntGameUI * 4, 2);
		}
	}
}
