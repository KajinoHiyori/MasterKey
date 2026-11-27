//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[meshfield.h]
// 
//========================================================
#ifndef _MESHFIELD_H_
#define	_MESHFIELD_H_
#include "main.h"

// マクロ定義
#define FIELD_SIZE		(2250.0f)	// 大きさ
#define	FIELD_WIDTH	(FIELD_SIZE / 2)	// 幅
#define FIELD_DEPTH	(FIELD_SIZE / 2)	// 奥行

// メッシュフィールドの構造体
typedef struct
{
	LPDIRECT3DVERTEXBUFFER9 pVtxBuff;	// 頂点バッファへのポインタ
	LPDIRECT3DINDEXBUFFER9 pIdxBuff;	// インデックスバッファへのポインタ
	D3DXMATRIX mtxWorld;				// ワールドマトリックス
	D3DXVECTOR3 pos;					// メッシュフィールドの位置
	D3DXVECTOR3 rot;					// メッシュフィールドの向き
	bool bUse;							// 使用状態
}MeshField;

// プロトタイプ宣言
void InitMeshField(void);
void UninitMeshField(void);
void UpdateMeshField(void);
void DrawMeshField(void);
void SetMeshField(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
MeshField *GetMeshField(void);
#endif
