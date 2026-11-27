//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[tutorialwall.cpp]
//
//======================================================================================
#include "tutorialwall.h"
#include "input.h"
#include "color.h"

// マクロ定義
#define NUM_TUTORIALWALL	(TUTORIALWALL_TYPE_MAX)					// テクスチャの最大数
#define SIZE				(0.0f)									// サイズ
#define WIDTH				(150.0f)								// 幅
#define DEPTH				(150.0f)								// 奥行
#define HEIGHT				(75.0f)									// 高さ

#define NOR_CAMERA			(D3DXVECTOR3(0.0f, 0.0f, -1.0f))		// カメラの説明[法線]
#define NOR_MOVE			(D3DXVECTOR3(1.0f, 0.0f, 0.0f))		// 移動の説明[法線]
#define NOR_KEY				(D3DXVECTOR3(-1.0f, 0.0f, 0.0f))		// カギの説明[法線]
#define NOR_PENWALL			(D3DXVECTOR3(0.0f, 0.0f, 1.0f))		// 説明の説明[法線]

#define ROT_CAMERA			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))			// カメラの説明[向き]
#define ROT_MOVE			(D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f))	// 移動の説明[向き]
#define ROT_KEY				(D3DXVECTOR3(0.0f, -D3DX_PI / 2, 0.0f))	// カギの説明[向き]
#define ROT_PENWALL			(D3DXVECTOR3(0.0f, D3DX_PI, 0.0f))		// 説明の説明[向き]

// テクスチャの読み込み
const char* c_apFilenameTutorialWall[NUM_TUTORIALWALL] =
{
	"data\\TEXTURE\\tutorial_000.png",	// [TUTORIALWALL_TYPE_CAMERA]
	"data\\TEXTURE\\tutorial_001.png",	// [TUTORIALWALL_TYPE_MOVE]
	"data\\TEXTURE\\tutorial_002.png",	// [TUTORIALWALL_TYPE_KEY]
	"data\\TEXTURE\\tutorial_003.png",	// [TUTORIALWALL_TYPE_PENWALL]
};

// グローバル変数
LPDIRECT3DTEXTURE9 g_apTextureTutorialWall[NUM_TUTORIALWALL] = {};	// テクスチャへのポインタ
LPDIRECT3DVERTEXBUFFER9 g_pVtxBuffTutorialWall = NULL;	// 頂点バッファへのポインタ
TutorialWall g_aTutorialWall[MAX_TUTORIALWALL];

//======================================================================================
// 説明の初期化処理
//======================================================================================
void InitTutorialWall(void)
{
	LPDIRECT3DDEVICE9 pDevice;	// デバイスへのポインタ
	// デバイスの取得
	pDevice = GetDevice();

	// テクスチャの読み込み
	for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < NUM_TUTORIALWALL; nCntTutorialWall++)
	{
		D3DXCreateTextureFromFile(pDevice, c_apFilenameTutorialWall[nCntTutorialWall], &g_apTextureTutorialWall[nCntTutorialWall]);
	}
	// 初期化
	for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < MAX_TUTORIALWALL; nCntTutorialWall++)
	{
		g_aTutorialWall[nCntTutorialWall].pos = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_aTutorialWall[nCntTutorialWall].rot = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		g_aTutorialWall[nCntTutorialWall].type = TUTORIALWALL_TYPE_CAMERA;
		g_aTutorialWall[nCntTutorialWall].bUse = false;
	}

	// 頂点バッファの生成
	pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * 4 * MAX_TUTORIALWALL,	// 確保するバッファのサイズ
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,									// 頂点フォーマット
		D3DPOOL_MANAGED,
		&g_pVtxBuffTutorialWall,
		NULL);

	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTutorialWall->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標の設定
	for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < MAX_TUTORIALWALL; nCntTutorialWall++, pVtx += 4)
	{
		// 頂点座標の設定
		pVtx[0].pos = D3DXVECTOR3(- WIDTH, HEIGHT, 0.0f);
		pVtx[1].pos = D3DXVECTOR3(+ WIDTH, HEIGHT, 0.0f);
		pVtx[2].pos = D3DXVECTOR3(- WIDTH, 0.0f, 0.0f);
		pVtx[3].pos = D3DXVECTOR3(+ WIDTH, 0.0f, 0.0f);

		// rhwの設定
		pVtx[0].nor = NOR_CAMERA;
		pVtx[1].nor = NOR_CAMERA;
		pVtx[2].nor = NOR_CAMERA;
		pVtx[3].nor = NOR_CAMERA;

		// 頂点カラーの設定
		pVtx[0].col = COLOR_WHITE;
		pVtx[1].col = COLOR_WHITE;
		pVtx[2].col = COLOR_WHITE;
		pVtx[3].col = COLOR_WHITE;

		// テクスチャ座標の設定
		pVtx[0].tex = D3DXVECTOR2(0.0f, 0.0f);
		pVtx[1].tex = D3DXVECTOR2(1.0f, 0.0f);
		pVtx[2].tex = D3DXVECTOR2(0.0f, 1.0f);
		pVtx[3].tex = D3DXVECTOR2(1.0f, 1.0f);
	}
	// 頂点バッファをアンロック
	g_pVtxBuffTutorialWall->Unlock();

	// 説明の設置
	SetTutorialWall(D3DXVECTOR3(0.0f, -50.0f, -200.0f), ROT_CAMERA, NOR_CAMERA, TUTORIALWALL_TYPE_CAMERA);		// カメラ
	SetTutorialWall(D3DXVECTOR3(0.0f, -50.0f, 200.0f), ROT_PENWALL, NOR_PENWALL, TUTORIALWALL_TYPE_PENWALL);	// 手前
	SetTutorialWall(D3DXVECTOR3(200.0f, -50.0f, 0.0f), ROT_KEY, NOR_KEY, TUTORIALWALL_TYPE_KEY);				// 左の説明
	SetTutorialWall(D3DXVECTOR3(-200.0f, -50.0f, 0.0f), ROT_MOVE, NOR_MOVE, TUTORIALWALL_TYPE_MOVE);			// 移動
}

//======================================================================================
// 説明の終了処理
//======================================================================================
void UninitTutorialWall(void)
{
	// テクスチャの破棄
	for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < NUM_TUTORIALWALL; nCntTutorialWall++)
	{
		if (g_apTextureTutorialWall[nCntTutorialWall] != NULL)
		{
			g_apTextureTutorialWall[nCntTutorialWall]->Release();
			g_apTextureTutorialWall[nCntTutorialWall] = NULL;
		}
	}
	
	// 頂点バッファの破棄
	if (g_pVtxBuffTutorialWall != NULL)
	{
		g_pVtxBuffTutorialWall->Release();
		g_pVtxBuffTutorialWall = NULL;
	}
}

//======================================================================================
// 説明の更新処理
//======================================================================================
void UpdateTutorialWall(void)
{
	
}

//======================================================================================
// 説明の描画処理
//======================================================================================
void DrawTutorialWall(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス

	for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < MAX_TUTORIALWALL; nCntTutorialWall++)
	{
		if (g_aTutorialWall[nCntTutorialWall].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aTutorialWall[nCntTutorialWall].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aTutorialWall[nCntTutorialWall].rot.y, g_aTutorialWall[nCntTutorialWall].rot.x, g_aTutorialWall[nCntTutorialWall].rot.z);
			D3DXMatrixMultiply(&g_aTutorialWall[nCntTutorialWall].mtxWorld, &g_aTutorialWall[nCntTutorialWall].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aTutorialWall[nCntTutorialWall].pos.x, g_aTutorialWall[nCntTutorialWall].pos.y, g_aTutorialWall[nCntTutorialWall].pos.z);
			D3DXMatrixMultiply(&g_aTutorialWall[nCntTutorialWall].mtxWorld, &g_aTutorialWall[nCntTutorialWall].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aTutorialWall[nCntTutorialWall].mtxWorld);

			// 頂点バッファをデータストリームに設定
			pDevice->SetStreamSource(0, g_pVtxBuffTutorialWall, 0, sizeof(VERTEX_3D));

			// 頂点フォーマットの設定
			pDevice->SetFVF(FVF_VERTEX_3D);

			// テクスチャの設定
			pDevice->SetTexture(0, g_apTextureTutorialWall[g_aTutorialWall[nCntTutorialWall].type]);

			// フィールドの描画
			pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, nCntTutorialWall * 4, 2);
		}
	}
}

//======================================================================================
// 説明のセット
//======================================================================================
void SetTutorialWall(D3DXVECTOR3 pos, D3DXVECTOR3 rot, D3DXVECTOR3 nor, TUTORIALWALL_TYPE type)
{
	VERTEX_3D* pVtx;
	// 頂点バッファをロックし、頂点情報へのポインタを取得
	g_pVtxBuffTutorialWall->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntTutorialWall = RESET_DATA; nCntTutorialWall < MAX_TUTORIALWALL; nCntTutorialWall++, pVtx += 4)
	{
		if (g_aTutorialWall[nCntTutorialWall].bUse == false)
		{
			g_aTutorialWall[nCntTutorialWall].pos = pos;
			g_aTutorialWall[nCntTutorialWall].rot = rot;
			g_aTutorialWall[nCntTutorialWall].type = type;
			g_aTutorialWall[nCntTutorialWall].bUse = true;

			// 法線の設定
			pVtx[0].nor = nor;
			pVtx[1].nor = nor;
			pVtx[2].nor = nor;
			pVtx[3].nor = nor;
			break;
		}
	}

	// 頂点バッファをアンロック
	g_pVtxBuffTutorialWall->Unlock();
}

//======================================================================================
// 説明の状態を渡す
//======================================================================================
TutorialWall* GetTutorialWall(void)
{
	return &g_aTutorialWall[RESET_DATA];
}
