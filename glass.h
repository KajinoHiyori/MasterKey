//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[glass.h]
// 
//========================================================
#ifndef _GLASS_H_
#define	_GLASS_H_
#include "main.h"

// マクロ定義
#define MAX_MAT		(16)	// マテリアルの最大数
#define MAX_GLASS	(5)		// ガラス戸の最大数

// モデルの種類
typedef struct
{
	LPD3DXMESH			pMesh;					// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER		pBuffMat;				// マテリアルへのポインタ
	DWORD				dwNumMat;				// マテリアルの数
	LPDIRECT3DTEXTURE9	apTexture[MAX_MAT];		// テクスチャへの	ポインタ
	D3DXVECTOR3			vtxMin;					// ブロックの大きさ(最小)
	D3DXVECTOR3			vtxMax;					// ブロックの大きさ(最大)
}GlassModel;

// モデルの数
typedef enum
{
	GLASSTYPE_000,		// ガラスの板正面
	GLASSTYPE_001,		// ガラスの板左右
	GLASSTYPE_002,		// ガラスの板天井
	GLASSTYPE_MAX
}GLASSTYPE;

// モデルの構造体
typedef struct
{
	D3DXMATRIX		mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3		pos;		// ガラス戸の位置
	D3DXVECTOR3		rot;		// ガラス戸の向き
	GLASSTYPE		type;		// モデルの種類
	int				nIdxShadow;	// 影のインデックス
	float			fSize;		// 大きさ
	bool			bUse;		// 使用状態
}Glass;

// プロトタイプ宣言
void InitGlass(void);
void UninitGlass(void);
void UpdateGlass(void);
void DrawGlass(void);
void SetGlass(D3DXVECTOR3 pos, D3DXVECTOR3 rot, GLASSTYPE type);
Glass* GetGlass(void);
#endif
