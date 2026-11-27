//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[meshwall.h]
// 
//========================================================
#ifndef _MESHSKY_H_
#define	_MESHSKY_H_
#include "main.h"

// 空の構造体
typedef struct
{
	LPDIRECT3DVERTEXBUFFER9 pVtxBuff;	// 頂点バッファへのポインタ
	LPDIRECT3DINDEXBUFFER9 pIdxBuff;	// インデックスバッファへのポインタ
	D3DXMATRIX mtxWorld;				// ワールドマトリックス
	D3DXVECTOR3 pos;					// メッシュフィールドの位置
	D3DXVECTOR3 rot;					// メッシュフィールドの向き
	D3DXCOLOR	col;					// 色
	bool bUse;							// 使用状態
}MeshWall;

// プロトタイプ宣言
void InitMeshWall(void);
void UninitMeshWall(void);
void UpdateMeshWall(void);
void DrawMeshWall(void);
void SetMeshWall(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
D3DXVECTOR3 GetMeshWallPos(void);
#endif
