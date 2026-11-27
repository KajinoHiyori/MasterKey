//======================================================================================
// 
// 3Dアクションゲーム_MASTER KEY[decoration.cpp]
//
//======================================================================================
#include "main.h"
#include "decoration.h"
#include "calculation.h"
#include "player.h"
#include "meshfield.h"
#include "goal.h"
#include "color.h"

// マクロ定義
#define NUM_DECORATION	(DECORATIONTYPE_MAX)	// モデルの数
#define BLANK			(0.001f)				// 空白
#define DEFAULT			(D3DXVECTOR3(0.0f, 0.0f, 0.0f))					// xyzが0.0fの場合
#define NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))					// 基本の法線
#define VTX_MIN			(D3DXVECTOR3(10000.0f, 10000.0f, 10000.0f))		// 飾りの大きさの初期化値(最小)
#define VTX_MAX			(D3DXVECTOR3(-10000.0f, -10000.0f, -10000.0f))	// 飾りの大きさの初期化値(最大)
#define SHADOW_000		(30.0f)		// 影の大きさ

// テクスチャの読み込み
const char* c_apFilenameDecoration[MAX_DECORATION] =
{
	"data\\MODEL\\decoration\\00_A.x",
	"data\\MODEL\\decoration\\01_B.x",
	"data\\MODEL\\decoration\\02_C.x",
	"data\\MODEL\\decoration\\03_D.x",
	"data\\MODEL\\decoration\\04_E.x",
	"data\\MODEL\\decoration\\05_F.x",
	"data\\MODEL\\decoration\\06_G.x",
	"data\\MODEL\\decoration\\07_H.x",
	"data\\MODEL\\decoration\\08_I.x",
	"data\\MODEL\\decoration\\09_J.x",
	"data\\MODEL\\decoration\\10_K.x",
	"data\\MODEL\\decoration\\11_L.x",
	"data\\MODEL\\decoration\\12_M.x",
	"data\\MODEL\\decoration\\13_N.x",
	"data\\MODEL\\decoration\\14_O.x",
	"data\\MODEL\\decoration\\15_P.x",
	"data\\MODEL\\decoration\\16_Q.x",
	"data\\MODEL\\decoration\\17_R.x",
	"data\\MODEL\\decoration\\18_S.x",
	"data\\MODEL\\decoration\\19_T.x",
	"data\\MODEL\\decoration\\20_U.x",
	"data\\MODEL\\decoration\\21_V.x",
	"data\\MODEL\\decoration\\22_W.x",
	"data\\MODEL\\decoration\\23_X.x",
	"data\\MODEL\\decoration\\24_Y.x",
	"data\\MODEL\\decoration\\25_Z.x",
	"data\\MODEL\\decoration\\26_Exclamation.x",
	"data\\MODEL\\decoration\\27_Question.x",
	"data\\MODEL\\decoration\\28_Space.x",
	"data\\MODEL\\decoration\\100_vase.x",
	"data\\MODEL\\decoration\\101_clock.x",
	"data\\MODEL\\decoration\\102_candy.x",
	"data\\MODEL\\decoration\\103_candybottle.x",
	"data\\MODEL\\coin\\coin_000.x",
	"data\\MODEL\\key\\key_000.x",
	"data\\MODEL\\key\\key_001.x",
	"data\\MODEL\\key\\key_002.x",
	"data\\MODEL\\block\\block_000.x",
};

// グローバル変数
DecorationModel g_aDecorationModel[NUM_DECORATION];		// モデルの種類を管理
Decoration g_aDecoration[MAX_DECORATION];		// 飾りの情報を格納

//======================================================================================
// 飾りの初期化処理
//======================================================================================
void InitDecoration(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATERIAL* pMat;
	int nNumVtx = RESET_DATA;	// 頂点数
	DWORD dwSizeFVF;			// 頂点フォーマットのサイズ
	BYTE* pVtxBuff;				// 頂点バッファへのポインタ

	// モデル情報の初期化
	for (int nCntModel = RESET_DATA; nCntModel < NUM_DECORATION; nCntModel++)
	{
		g_aDecorationModel[nCntModel].pMesh = NULL;
		g_aDecorationModel[nCntModel].pBuffMat = NULL;
		g_aDecorationModel[nCntModel].dwNumMat = RESET_DATA;
		g_aDecorationModel[nCntModel].vtxMax = VTX_MAX;
		g_aDecorationModel[nCntModel].vtxMin = VTX_MIN;
	}

	// Xファイルの読み込み
	for (int nCntModel = RESET_DATA; nCntModel < NUM_DECORATION; nCntModel++)
	{
		D3DXVECTOR3 vtxMin = VTX_MIN;	// 飾りの大きさをローカルで保存
		D3DXVECTOR3 vtxMax = VTX_MAX;	// 飾りの大きさをローカルで保存

		D3DXLoadMeshFromX(c_apFilenameDecoration[nCntModel], D3DXMESH_SYSTEMMEM, pDevice, NULL, &g_aDecorationModel[nCntModel].pBuffMat, NULL, &g_aDecorationModel[nCntModel].dwNumMat, &g_aDecorationModel[nCntModel].pMesh);

		// 頂点数を取得
		nNumVtx = g_aDecorationModel[nCntModel].pMesh->GetNumVertices();

		// 頂点フォーマットのサイズを取得
		dwSizeFVF = D3DXGetFVFVertexSize(g_aDecorationModel[nCntModel].pMesh->GetFVF());

		// 頂点バッファをロック
		g_aDecorationModel[nCntModel].pMesh->LockVertexBuffer(D3DLOCK_READONLY, (void**)&pVtxBuff);

		// 飾りの大きさを取得
		for (int nCntVtx = RESET_DATA; nCntVtx < nNumVtx; nCntVtx++, pVtxBuff += dwSizeFVF)
		{
			D3DXVECTOR3 vtx = *(D3DXVECTOR3*)pVtxBuff;	// 頂点座標の代入
			// X座標の比較
			if (vtxMin.x >= vtx.x)		// 保存されている最小のX座標より小さい場合
			{
				vtxMin.x = vtx.x;
			}
			else if (vtxMax.x <= vtx.x)	// 保存されている最大のX座標より大きい場合
			{
				vtxMax.x = vtx.x;
			}

			// Y座標の比較
			if (vtxMin.y >= vtx.y)		// 保存されている最小のY座標より小さい場合
			{
				vtxMin.y = vtx.y;
			}
			else if (vtxMax.y <= vtx.y)	// 保存されている最大のY座標より大きい場合
			{
				vtxMax.y = vtx.y;
			}

			// Z座標の比較
			if (vtxMin.z >= vtx.z)		// 保存されている最小のZ座標より小さい場合
			{
				vtxMin.z = vtx.z;
			}
			else if (vtxMax.z <= vtx.z)	// 保存されている最大のZ座標より大きい場合
			{
				vtxMax.z = vtx.z;
			}
		}

		// 頂点バッファをアンロック
		g_aDecorationModel[nCntModel].pMesh->UnlockVertexBuffer();

		// 飾りの当たり判定を各配列に代入
		g_aDecorationModel[nCntModel].vtxMin = vtxMin;
		g_aDecorationModel[nCntModel].vtxMax = vtxMax;

		// マテリアルデータへのポインタを取得
		pMat = (D3DXMATERIAL*)g_aDecorationModel[nCntModel].pBuffMat->GetBufferPointer();

		// テクスチャの読み込み
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aDecorationModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (pMat[nCntMat].pTextureFilename != NULL)	// テクスチャファイルが存在する場合
			{
				D3DXCreateTextureFromFile(pDevice, pMat[nCntMat].pTextureFilename, &g_aDecorationModel[nCntModel].apTexture[nCntMat]);
			}
		}
	}

	// 飾り情報の初期化
	for (int nCntDecoration = RESET_DATA; nCntDecoration < MAX_DECORATION; nCntDecoration++)
	{
		g_aDecoration[nCntDecoration].pos = DEFAULT;
		g_aDecoration[nCntDecoration].rot = DEFAULT;
		g_aDecoration[nCntDecoration].type = DECORATIONTYPE_A;
		g_aDecoration[nCntDecoration].fSize = g_aDecorationModel[g_aDecoration[nCntDecoration].type].vtxMax.x;
		g_aDecoration[nCntDecoration].bUse = false;
	}
}

//======================================================================================
// 飾りの終了処理
//======================================================================================
void UninitDecoration(void)
{
	// メッシュの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_DECORATION; nCntModel++)
	{
		if (g_aDecorationModel[nCntModel].pMesh != NULL)
		{
			g_aDecorationModel[nCntModel].pMesh->Release();
			g_aDecorationModel[nCntModel].pMesh = NULL;
		}
	}

	// テクスチャの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_DECORATION; nCntModel++)
	{
		for (int nCntMat = RESET_DATA; nCntMat < (int)g_aDecorationModel[nCntModel].dwNumMat; nCntMat++)
		{
			if (g_aDecorationModel[nCntModel].apTexture[nCntMat] != NULL)
			{
				g_aDecorationModel[nCntModel].apTexture[nCntMat]->Release();
				g_aDecorationModel[nCntModel].apTexture[nCntMat] = NULL;
			}
		}
	}

	// マテリアルの破棄
	for (int nCntModel = RESET_DATA; nCntModel < NUM_DECORATION; nCntModel++)
	{
		if (g_aDecorationModel[nCntModel].pBuffMat != NULL)
		{
			g_aDecorationModel[nCntModel].pBuffMat->Release();
			g_aDecorationModel[nCntModel].pBuffMat = NULL;
		}
	}
}

//======================================================================================
// 飾りの更新処理
//======================================================================================
void UpdateDecoration(void)
{
	for (int nCntDecoration = RESET_DATA; nCntDecoration < MAX_DECORATION; nCntDecoration++)
	{
		if (g_aDecoration[nCntDecoration].bUse == true)
		{
			// コイン/カギの飾りは自動回転する
			if (g_aDecoration[nCntDecoration].type == DECORATIONTYPE_COIN1)
			{
				g_aDecoration[nCntDecoration].rot.y -= 0.07f;
			}
			else if (g_aDecoration[nCntDecoration].type == DECORATIONTYPE_REDKEY ||
				g_aDecoration[nCntDecoration].type == DECORATIONTYPE_GREENKEY ||
				g_aDecoration[nCntDecoration].type == DECORATIONTYPE_CYANKEY)
			{
				g_aDecoration[nCntDecoration].rot.y += 0.05f;
			}

			// 角度補正
			g_aDecoration[nCntDecoration].rot.y = AngleCorrection(g_aDecoration[nCntDecoration].rot.y);
		}
	}
}

//======================================================================================
// 飾りの描画処理
//======================================================================================
void DrawDecoration(void)
{
	LPDIRECT3DDEVICE9 pDevice = GetDevice();	// デバイスの取得
	D3DXMATRIX mtxRot, mtxTrans;	// 計算用マトリックス
	D3DMATERIAL9 matDef;	// 現在のマテリアルを保存
	D3DXMATERIAL* pMat;		// マテリアルデータへのポインタ
	Goal* pGoal = GetGoal();
	MODE mode = GetMode();

	// マテリアルの色を保存
	float fRed = 0.0f;
	float fGreen = 0.0f;
	float fBlue = 0.0f;

	for (int nCntDecoration = RESET_DATA; nCntDecoration < MAX_DECORATION; nCntDecoration++)
	{
		if (g_aDecoration[nCntDecoration].bUse == true)
		{
			// ワールドマトリックスの初期化(デフォルトの値にする)
			D3DXMatrixIdentity(&g_aDecoration[nCntDecoration].mtxWorld);

			// 向きを反映
			D3DXMatrixRotationYawPitchRoll(&mtxRot, g_aDecoration[nCntDecoration].rot.y, g_aDecoration[nCntDecoration].rot.x, g_aDecoration[nCntDecoration].rot.z);
			D3DXMatrixMultiply(&g_aDecoration[nCntDecoration].mtxWorld, &g_aDecoration[nCntDecoration].mtxWorld, &mtxRot);

			// 位置を反映
			D3DXMatrixTranslation(&mtxTrans, g_aDecoration[nCntDecoration].pos.x, g_aDecoration[nCntDecoration].pos.y, g_aDecoration[nCntDecoration].pos.z);
			D3DXMatrixMultiply(&g_aDecoration[nCntDecoration].mtxWorld, &g_aDecoration[nCntDecoration].mtxWorld, &mtxTrans);

			// ワールドマトリックスの設定
			pDevice->SetTransform(D3DTS_WORLD, &g_aDecoration[nCntDecoration].mtxWorld);

			// 現在のマテリアルを取得
			pDevice->GetMaterial(&matDef);

			// マテリアルデータへのポインタを取得
			pMat = (D3DXMATERIAL*)g_aDecorationModel[g_aDecoration[nCntDecoration].type].pBuffMat->GetBufferPointer();

			for (int nCntMat = RESET_DATA; nCntMat < (int)g_aDecorationModel[g_aDecoration[nCntDecoration].type].dwNumMat; nCntMat++)
			{
				// 現在のマテリアルの色を保存
				fRed = pMat[nCntMat].MatD3D.Diffuse.r;
				fGreen = pMat[nCntMat].MatD3D.Diffuse.g;
				fBlue = pMat[nCntMat].MatD3D.Diffuse.b;

				if ((mode == MODE_GAME && pGoal->state == GOALSTATE_NOTGOAL) || mode == MODE_TUTORIAL)
				{
					pMat[nCntMat].MatD3D.Diffuse.r = 0.7f;
					pMat[nCntMat].MatD3D.Diffuse.g = 0.7f;
					pMat[nCntMat].MatD3D.Diffuse.b = 0.7f;
				}
				// マテリアルの設定
				pDevice->SetMaterial(&pMat[nCntMat].MatD3D);

				// テクスチャの設定
				pDevice->SetTexture(0, g_aDecorationModel[g_aDecoration[nCntDecoration].type].apTexture[nCntMat]);

				// 飾りパーツの描画
				g_aDecorationModel[g_aDecoration[nCntDecoration].type].pMesh->DrawSubset(nCntMat);	// ここでモデルの形を指定しているため、g_aDecorationModelの中身を設定する必要がある
			
				// 元のマテリアルの色に戻す
				pMat[nCntMat].MatD3D.Diffuse.r = fRed;
				pMat[nCntMat].MatD3D.Diffuse.g = fGreen;
				pMat[nCntMat].MatD3D.Diffuse.b = fBlue;

			}

			// 保存していたマテリアルに戻す
			pDevice->SetMaterial(&matDef);
		}
	}
}

//======================================================================================
// 飾りとの当たり判定
//======================================================================================
bool CollisionDecoration(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax)
{
	Player* pPlayer = GetPlayer();
	float posX = pPlayer->pos.x;
	float posY = pPlayer->pos.y;
	float posZ = pPlayer->pos.z;
	bool bLand = false;

	for (int nCntBlock = RESET_DATA; nCntBlock < MAX_DECORATION; nCntBlock++)
	{
		if (g_aDecoration[nCntBlock].bUse == true)
		{
			// ブロックの高度の範囲に収まっているとき、XZ方向の当たり判定を行う
			if (pPos->y + vtxMax.y > g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.y &&	// ブロックの下端より大きい
				pPos->y + vtxMin.y < g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.y)	// ブロックの上端より小さい
			{
				// X方向の当たり判定
				if (pPos->z + vtxMax.z > g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.z &&	// ブロックの手前より奥にいる
					pPos->z + vtxMin.z < g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.z)	// ブロックの奥より手前にいる
				{
					if (pPosOld->x + vtxMax.x < g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.x &&	// 前回の位置がブロックの左側より左にある &&
						pPos->x + vtxMax.x > g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.x)		// 今回の位置がブロックの左端より右にいる(めり込んでいる)
					{
						pPos->x = g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.x - vtxMax.x - BLANK;
						pMove->x = RESET_DATA;
					}
					if (pPosOld->x + vtxMin.x > g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.x &&	// 前回の位置がブロックの左側より左にある &&
						pPos->x + vtxMin.x < g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.x)		// 今回の位置がブロックの左端より右にいる(めり込んでいる)
					{
						pPos->x = g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.x - vtxMin.x + BLANK;
						pMove->x = RESET_DATA;
					}
				}

				// Z方向の当たり判定
				if (pPos->x + vtxMax.x > g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.x &&	// ブロックの左端より右にいる
					pPos->x + vtxMin.x < g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.x)	// ブロックの右端より左にいる
				{
					if (pPosOld->z + vtxMax.x <= g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.z &&	// 前回の位置がブロックの手前より前にある &&
						pPos->z + vtxMax.x >= g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.z)		// 今回の位置がブロックの手前より奥にいる(めり込んでいる)
					{
						pPos->z = g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.z - vtxMax.z;
						pMove->z = RESET_DATA;
					}
					if (pPosOld->z + vtxMin.z >= g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.z &&	// 前回の位置がブロックの奥より奥にある &&
						pPos->z + vtxMin.z <= g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.z)		// 今回の位置がブロックの奥より手前にいる(めり込んでいる)
					{
						pPos->z = g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.z - vtxMin.z;
						pMove->z = RESET_DATA;
					}
				}
			}

			if (pPos->x + vtxMax.x > g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.x &&	// ブロックの左端より右にいる
				pPos->x + vtxMin.x < g_aDecoration[nCntBlock].pos.x + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.x &&	// ブロックの右端より左にいる
				pPos->z + vtxMax.z > g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.z &&	// ブロックの手前より奥にいる
				pPos->z + vtxMin.z < g_aDecoration[nCntBlock].pos.z + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.z)	// ブロックの奥より手前にいる
			{
				if (pPosOld->y + vtxMax.y > g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.y &&	// 前回の位置がブロックの上端より上にある
					pPos->y + vtxMin.y < g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.y)		// 今回の位置がブロックの上端より下にある
				{
					pPos->y = g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMax.y - vtxMin.y;
					pMove->y = RESET_DATA;
					bLand = true;
				}
				if (pPosOld->y + vtxMax.y < g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.y &&	// 前回の位置がブロックの下端より下にある
					pPos->y + vtxMax.y > g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.y)		// 今回の位置がブロックの下端より上にある
				{
					pPos->y = g_aDecoration[nCntBlock].pos.y + g_aDecorationModel[g_aDecoration[nCntBlock].type].vtxMin.y - vtxMax.y;
					pMove->y = RESET_DATA;
				}
			}
		}
	}
	return bLand;
}

//======================================================================================
// 飾りを配置
//======================================================================================
void SetDecoration(D3DXVECTOR3 pos, D3DXVECTOR3 rot, DECORATIONTYPE type)
{
	for (int nCntDecoration = RESET_DATA; nCntDecoration < MAX_DECORATION; nCntDecoration++)
	{
		if (g_aDecoration[nCntDecoration].bUse == false)
		{
			g_aDecoration[nCntDecoration].pos = pos;
			g_aDecoration[nCntDecoration].rot = rot;
			g_aDecoration[nCntDecoration].type = type;
			g_aDecoration[nCntDecoration].bUse = true;
			break;
		}
	}
}

//======================================================================================
// 飾りを設置
//======================================================================================
void SetCredit(void)
{
	// 正面方向から解読[CREATOR NEBULA GAME]
	{
		SetDecoration(D3DXVECTOR3(-400.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_C);
		SetDecoration(D3DXVECTOR3(-370.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_R);
		SetDecoration(D3DXVECTOR3(-340.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(-310.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-280.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_T);
		SetDecoration(D3DXVECTOR3(-250.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-220.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_R);

		SetDecoration(D3DXVECTOR3(-400.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(-370.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(-340.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_B);
		SetDecoration(D3DXVECTOR3(-310.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(-280.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_L);
		SetDecoration(D3DXVECTOR3(-250.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-220.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-190.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(-160.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-130.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_M);
		SetDecoration(D3DXVECTOR3(-100.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_E);
	}

	// 奥の空白を埋める
	{
		SetDecoration(D3DXVECTOR3(-190.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-160.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-130.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-100.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);

		SetDecoration(D3DXVECTOR3(-70.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-40.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(0.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(40.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(70.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);

		SetDecoration(D3DXVECTOR3(-70.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-40.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(0.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(40.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(70.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);

		SetDecoration(D3DXVECTOR3(190.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(160.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(130.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(100.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
	}

	// 背面方向から解読[CREATOR NEBULA GAME]
	{
		SetDecoration(D3DXVECTOR3(400.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_C);
		SetDecoration(D3DXVECTOR3(370.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_R);
		SetDecoration(D3DXVECTOR3(340.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(310.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(280.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_T);
		SetDecoration(D3DXVECTOR3(250.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(220.0f, -27.0f, 480.0f), DEFAULT, DECORATIONTYPE_R);

		SetDecoration(D3DXVECTOR3(400.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(370.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(340.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_B);
		SetDecoration(D3DXVECTOR3(310.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(280.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_L);
		SetDecoration(D3DXVECTOR3(250.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(220.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(190.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(160.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(130.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_M);
		SetDecoration(D3DXVECTOR3(100.0f, -57.0f, 480.0f), DEFAULT, DECORATIONTYPE_E);
	}

	// 正面方向から解読 [SOUNDS MAOU DAMASHII ONJIN]
	{
		SetDecoration(D3DXVECTOR3(-400.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(-370.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-340.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(-310.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(-280.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_D);
		SetDecoration(D3DXVECTOR3(-250.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(-220.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-190.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-160.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-130.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(-100.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_J);
		SetDecoration(D3DXVECTOR3(-70.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(-40.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_N);

		SetDecoration(D3DXVECTOR3(-400.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_M);
		SetDecoration(D3DXVECTOR3(-370.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-340.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-310.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(-280.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-250.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_D);
		SetDecoration(D3DXVECTOR3(-220.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-190.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_M);
		SetDecoration(D3DXVECTOR3(-160.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-130.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(-100.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_H);
		SetDecoration(D3DXVECTOR3(-70.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(-40.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_I);
	}

	// 手前の空白を埋める[]
	{
		SetDecoration(D3DXVECTOR3(0.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(0.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
	}

	// 背面方向から解読 [SOUNDS MAOU DAMASHII ONJIN]
	{
		SetDecoration(D3DXVECTOR3(400.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(370.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(340.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(310.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(280.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_D);
		SetDecoration(D3DXVECTOR3(250.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(220.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(190.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(160.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(130.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(100.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_J);
		SetDecoration(D3DXVECTOR3(70.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(40.0f, -27.0f, -480.0f), DEFAULT, DECORATIONTYPE_N);

		SetDecoration(D3DXVECTOR3(400.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_M);
		SetDecoration(D3DXVECTOR3(370.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(340.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(310.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(280.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(250.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_D);
		SetDecoration(D3DXVECTOR3(220.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(190.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_M);
		SetDecoration(D3DXVECTOR3(160.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(130.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(100.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_H);
		SetDecoration(D3DXVECTOR3(70.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(40.0f, -57.0f, -480.0f), DEFAULT, DECORATIONTYPE_I);
	}

	// 左の壁[THANK YOU FOR PLAYING!! SPECIAL THANKS DEBUGGER YOU!]
	{
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 410.0f), DEFAULT, DECORATIONTYPE_T);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 380.0f), DEFAULT, DECORATIONTYPE_H);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 350.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 320.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 290.0f), DEFAULT, DECORATIONTYPE_K);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 260.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 230.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 200.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 170.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 140.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 110.0f), DEFAULT, DECORATIONTYPE_F);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 80.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 50.0f), DEFAULT, DECORATIONTYPE_R);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, 20.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -10.0f), DEFAULT, DECORATIONTYPE_P);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -40.0f), DEFAULT, DECORATIONTYPE_L);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -70.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -100.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -130.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -160.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -190.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -220.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -250.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -280.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -310.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -340.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -370.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(-480.0f, -27.0f, -400.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);

		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 410.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 380.0f), DEFAULT, DECORATIONTYPE_P);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 350.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 320.0f), DEFAULT, DECORATIONTYPE_C);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 290.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 260.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 230.0f), DEFAULT, DECORATIONTYPE_L);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 200.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 170.0f), DEFAULT, DECORATIONTYPE_T);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 140.0f), DEFAULT, DECORATIONTYPE_H);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 110.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 80.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 50.0f), DEFAULT, DECORATIONTYPE_K);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, 20.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -10.0f), DEFAULT, DECORATIONTYPE_SPACE);

		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -40.0f), DEFAULT, DECORATIONTYPE_D);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -70.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -100.0f), DEFAULT, DECORATIONTYPE_B);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -130.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -160.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -190.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -220.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -250.0f), DEFAULT, DECORATIONTYPE_R);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -280.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -310.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -340.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -370.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(-480.0f, -57.0f, -400.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
	}

	// 右の壁[THANK YOU FOR PLAYING!! SPECIAL THANKS DEBUGGER YOU!]
	{
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 410.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 380.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 350.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 320.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 290.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 260.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 230.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 200.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 170.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 140.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 110.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 80.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 50.0f), DEFAULT, DECORATIONTYPE_L);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, 20.0f), DEFAULT, DECORATIONTYPE_P);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -10.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -40.0f), DEFAULT, DECORATIONTYPE_R);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -70.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -100.0f), DEFAULT, DECORATIONTYPE_F);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -130.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -160.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -190.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -220.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -250.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -280.0f), DEFAULT, DECORATIONTYPE_K);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -310.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -340.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -370.0f), DEFAULT, DECORATIONTYPE_H);
		SetDecoration(D3DXVECTOR3(480.0f, -27.0f, -400.0f), DEFAULT, DECORATIONTYPE_T);

		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 410.0f), DEFAULT, DECORATIONTYPE_EXCLAMATION);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 380.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 350.0f), DEFAULT, DECORATIONTYPE_O);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 320.0f), DEFAULT, DECORATIONTYPE_Y);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 290.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 260.0f), DEFAULT, DECORATIONTYPE_R);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 230.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 200.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 170.0f), DEFAULT, DECORATIONTYPE_G);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 140.0f), DEFAULT, DECORATIONTYPE_U);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 110.0f), DEFAULT, DECORATIONTYPE_B);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 80.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 50.0f), DEFAULT, DECORATIONTYPE_D);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, 20.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -10.0f), DEFAULT, DECORATIONTYPE_S);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -40.0f), DEFAULT, DECORATIONTYPE_K);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -70.0f), DEFAULT, DECORATIONTYPE_N);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -100.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -130.0f), DEFAULT, DECORATIONTYPE_H);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -160.0f), DEFAULT, DECORATIONTYPE_T);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -190.0f), DEFAULT, DECORATIONTYPE_SPACE);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -220.0f), DEFAULT, DECORATIONTYPE_L);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -250.0f), DEFAULT, DECORATIONTYPE_A);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -280.0f), DEFAULT, DECORATIONTYPE_I);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -310.0f), DEFAULT, DECORATIONTYPE_C);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -340.0f), DEFAULT, DECORATIONTYPE_E);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -370.0f), DEFAULT, DECORATIONTYPE_P);
		SetDecoration(D3DXVECTOR3(480.0f, -57.0f, -400.0f), DEFAULT, DECORATIONTYPE_S);
	}

	// 花瓶の設置
	{
		SetDecoration(D3DXVECTOR3(550.0f, -50.0f, 550.0f), D3DXVECTOR3(0.0f, 0.0f, 0.0f), DECORATIONTYPE_VASE);
		SetDecoration(D3DXVECTOR3(550.0f, -50.0f, -550.0f), D3DXVECTOR3(0.0f, D3DX_PI / 2, 0.0f), DECORATIONTYPE_VASE);
		SetDecoration(D3DXVECTOR3(-550.0f, -50.0f, 550.0f), D3DXVECTOR3(0.0f, D3DX_PI, 0.0f), DECORATIONTYPE_VASE);
		SetDecoration(D3DXVECTOR3(-550.0f, -50.0f, -550.0f), D3DXVECTOR3(0.0f, -D3DX_PI / 2, 0.0f), DECORATIONTYPE_VASE);
	}

	// 時計の設置
	{
		SetDecoration(D3DXVECTOR3(300.0f, -50.0f, 700.0f), DEFAULT, DECORATIONTYPE_CLOCK);
	}

	// 飴の設置(半透明のオブジェクトを含むため、最後に設置)
	{
		SetDecoration(D3DXVECTOR3(-300.0f, -50.0f, -800.0f), DEFAULT, DECORATIONTYPE_CANDY);
		SetDecoration(D3DXVECTOR3(-300.0f, -50.0f, -800.0f), DEFAULT, DECORATIONTYPE_CANDYBOTTLE);
	}
}

//======================================================================================
// 飾りの情報を渡す
//======================================================================================
Decoration* GetDecoration(void)
{
	return &g_aDecoration[RESET_DATA];
}