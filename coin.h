//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[coin.h]
// 
//========================================================
#ifndef _COIN_H_
#define	_COIN_H_
#include "main.h"

// マクロ定義
#define MAX_MAT			(16)	// マテリアルの最大数
#define MAX_COIN		(512)	// コインの最大数

// モデルの種類
typedef struct
{
	LPD3DXMESH			pMesh;					// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER		pBuffMat;				// マテリアルへのポインタ
	DWORD				dwNumMat;				// マテリアルの数
	LPDIRECT3DTEXTURE9	apTexture[MAX_MAT];		// テクスチャへの	ポインタ
	D3DXVECTOR3			vtxMin;					// コインの大きさ(最小)
	D3DXVECTOR3			vtxMax;					// コインの大きさ(最大)
}CoinModel;

// モデルの数
typedef enum
{
	COINTYPE_ONE,	// コインの種類[1枚]
	COINTYPE_27,	// コインの種類[27枚]
	COINTYPE_LOW,	// 低価値コイン[1枚]
	COINTYPE_LOW27,	// 低価値コイン[27枚]
	COINTYPE_MAX
}COINTYPE;

// モデルの構造体
typedef struct
{
	D3DXMATRIX		mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3		pos;		// コインの位置
	D3DXVECTOR3		posOld;		// コインの位置
	D3DXVECTOR3		rot;		// コインの向き
	D3DXVECTOR3		move;		// 移動量
	COINTYPE		type;		// モデルの種類
	int				nIdxShadow;	// 影のインデックス
	bool			bUse;		// 使用状態
}Coin;

// プロトタイプ宣言
void InitCoin(void);
void UninitCoin(void);
void UpdateCoin(void);
void DrawCoin(void);
void CoinRain(void);
void SetCoin(D3DXVECTOR3 pos, D3DXVECTOR3 rot, COINTYPE type);
void CollisionCoin(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax);
Coin* GetCoin(void);
#endif
