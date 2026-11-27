//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[meshring.h]
// 
//========================================================
#ifndef _MESHRING_H_
#define	_MESHRING_H_
#include "main.h"

// リングの種類
typedef enum
{
	RINGTYPE_NONE = 0,	// 何もしていない状態
	RINGTYPE_LANDING,	// 着地
	RINGTYPE_MAX
}RINGTYPE;

// メッシュ空の構造体
typedef struct
{
	LPDIRECT3DVERTEXBUFFER9 pVtxBuff;	// 頂点バッファへのポインタ
	LPDIRECT3DINDEXBUFFER9 pIdxBuff;	// インデックスバッファへのポインタ
	D3DXMATRIX mtxWorld;				// ワールドマトリックス
	D3DXVECTOR3 pos;					// メッシュフィールドの位置
	D3DXVECTOR3 rot;					// メッシュフィールドの向き
	D3DXCOLOR colInside;				// 内側の色
	D3DXCOLOR colOutside;				// 外側の色
	RINGTYPE type;						// 種類
	float fInside;					// 大きさ(内側)
	float fOutside;					// 大きさ(外側)
	int nLife;							// 寿命
	bool bUse;							// 使用状態
}MeshRing;

// プロトタイプ宣言
void InitMeshRing(void);
void UninitMeshRing(void);
void UpdateMeshRing(void);
void DrawMeshRing(void);
void SetMeshRing(D3DXVECTOR3 pos, D3DXVECTOR3 rot, RINGTYPE type, float fInside, float fOutside, int nLife);
MeshRing *GetMeshRing(void);
#endif
