//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[timer.cpp]
// 
//======================================================================================
#include "main.h"
#include "timer.h"
#include "game.h"
#include "player.h"
#include "score.h"
#include "color.h"

// マクロ定義
#define NUM_PLACE	(3)			// タイマーの表示桁数
#define TIME_LIMIT	(100)		// 制限時間
#define COUNT_FPS	(60)		// 処理を回すフレーム数
#define TIMER_LEFT	(580.0f)	// タイマーの左端
#define TIMER_ABOVE	(35.0f)					// タイマーの上端
#define NUM_SIZE	(40)						// 数字のサイズ
#define TIMER_BELOW	(TIMER_ABOVE + NUM_SIZE)	// タイマーの下端
#define TIMER_RED	(15)						// タイマーが赤くなる

// グローバル変数
LPDIRECT3DTEXTURE9 g_pTextureTimer = NULL;
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffTimer = NULL;
D3DXVECTOR3 g_posTimer;	// タイマーの位置
int g_nTimer;			// タイマーの値
TIMER g_timermode = TIMER_STOP;		// タイマーの状態

//======================================================================================
// タイマーの初期化処理
//======================================================================================
void InitTimer(void)
{
	LPDIRECT3DDEVICE9 pDevice;
	int aTexU[NUM_PLACE];	// 各桁の数値を格納

	// デバイスの取得
	pDevice = GetDevice();
	// テクスチャの読み込み
	D3DXCreateTextureFromFile(pDevice, "data\\TEXTURE\\number.png", &g_pTextureTimer);

	g_posTimer = D3DXVECTOR3(TIMER_LEFT, TIMER_ABOVE, 0.0f);
	g_nTimer = TIME_LIMIT;

	aTexU[0] = g_nTimer % 1000 / 100;
	aTexU[1] = g_nTimer % 100 / 10;
	aTexU[2] = g_nTimer % 10 / 1;

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_2D) * 4 * NUM_PLACE,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_2D,
		D3DPOOL_MANAGED,
		&g_pVtxBuffTimer,
		NULL);

	VERTEX_2D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTimer->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntTimer = RESET_DATA; nCntTimer < NUM_PLACE; nCntTimer++)
	{
		// 位置の設定
		pVtx[0].pos.x = g_posTimer.x + nCntTimer * NUM_SIZE;
		pVtx[0].pos.y = g_posTimer.y;
		pVtx[0].pos.z = g_posTimer.z;
		pVtx[1].pos.x = g_posTimer.x + nCntTimer * NUM_SIZE + NUM_SIZE;
		pVtx[1].pos.y = g_posTimer.y;
		pVtx[1].pos.z = g_posTimer.z;
		pVtx[2].pos.x = g_posTimer.x + nCntTimer * NUM_SIZE;
		pVtx[2].pos.y = g_posTimer.y + NUM_SIZE;
		pVtx[2].pos.z = g_posTimer.z;
		pVtx[3].pos.x = g_posTimer.x + nCntTimer * NUM_SIZE + NUM_SIZE;
		pVtx[3].pos.y = g_posTimer.y + NUM_SIZE;
		pVtx[3].pos.z = g_posTimer.z;

		// rhwの設定
		pVtx[0].rhw = 1.0f;
		pVtx[1].rhw = 1.0f;
		pVtx[2].rhw = 1.0f;
		pVtx[3].rhw = 1.0f;

		// 色の設定
		pVtx[0].col = COLOR_PURPLE;
		pVtx[1].col = COLOR_PURPLE;
		pVtx[2].col = COLOR_PURPLE;
		pVtx[3].col = COLOR_PURPLE;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f + 0.1f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f + 0.1f, 1.0f);

		pVtx += 4;
	}
	// 頂点バッファをアンロック
	g_pVtxBuffTimer->Unlock();

	// タイマーの状態を設定
	g_timermode = TIMER_OPERATION;
}

//======================================================================================
// タイマーの終了処理
//======================================================================================
void UninitTimer(void)
{
	// テクスチャの破棄
	if (g_pTextureTimer != NULL)
	{
		g_pTextureTimer->Release();
		g_pTextureTimer = NULL;
	}

	// 頂点バッファの破棄
	if (g_pVtxBuffTimer != NULL)
	{
		g_pVtxBuffTimer->Release();
		g_pVtxBuffTimer = NULL;
	}
}

//======================================================================================
// タイマーの更新処理
//======================================================================================
void UpdateTimer(void)
{
	int aTexU[NUM_PLACE];	// 各桁の数値を格納
	static int nCntTime = RESET_DATA;	// 経過時間の計測
	GAMESTATE gameState = GetGameState();
	Player* pPlayer = GetPlayer();

	switch (g_timermode)
	{
	case TIMER_STOP:	// タイマーが停止状態
		return;
		break;
	case TIMER_OPERATION:	// タイマーが稼働中
		if (gameState == GAMESTATE_END)
		{
			return;
		}

		nCntTime++;
		if (nCntTime >= COUNT_FPS)
		{
			g_nTimer--;
			nCntTime = RESET_DATA;
		}

		if (g_nTimer <= RESET_DATA)
		{
			g_timermode = TIMER_STOP;
			g_nTimer = RESET_DATA;
		}

		aTexU[0] = g_nTimer % 1000 / 100;
		aTexU[1] = g_nTimer % 100 / 10;
		aTexU[2] = g_nTimer % 10 / 1;


		VERTEX_2D* pVtx;
		// 頂点バッファをロックし、頂点情報へのポインタを取得
		g_pVtxBuffTimer->Lock(0, 0, (void**)&pVtx, 0);
		for (int nCntTimer = RESET_DATA; nCntTimer < NUM_PLACE; nCntTimer++, pVtx += 4)
		{
			// テクスチャ座標の設定
			pVtx[0].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f, 0.0f);
			pVtx[1].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f + 0.1f, 0.0f);
			pVtx[2].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f, 1.0f);
			pVtx[3].tex = D3DXVECTOR2(aTexU[nCntTimer] * 0.1f + 0.1f, 1.0f);

			if (g_nTimer <= TIMER_RED)
			{
				// 色の設定
				pVtx[0].col = COLOR_RED;
				pVtx[1].col = COLOR_RED;
				pVtx[2].col = COLOR_RED;
				pVtx[3].col = COLOR_RED;
			}
		}
		// 頂点バッファをアンロック
		g_pVtxBuffTimer->Unlock();
		break;
	}
}

//======================================================================================
// タイマーの描画処理
//======================================================================================
void DrawTimer(void)
{
	int nCntTimer;

	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, g_pVtxBuffTimer, 0, sizeof(VERTEX_2D));

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_2D);
	// テクスチャの設定
	pDevice->SetTexture(0, g_pTextureTimer);

	for (nCntTimer = 0; nCntTimer < NUM_PLACE; nCntTimer++)
	{
		// ポリゴンの描画
		pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntTimer * 4, 2);
	}
}

//======================================================================================
// タイマーの設定
//======================================================================================
void SetTimer(TIMER timer)
{
	g_timermode = timer;
}

//======================================================================================
// タイマー情報の取得
//======================================================================================
TIMER GetTimer(void)
{
	return g_timermode;
}

//======================================================================================
// 残り時間の取得
//======================================================================================
int GetNowTime(void)
{ 
	return g_nTimer;
}

//======================================================================================
// 時間を追加
//======================================================================================
void AddTime(int nTime)
{
	g_nTimer += nTime;
}
