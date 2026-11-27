//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[decoration.h]
// 
//========================================================
#ifndef _DECORATION_H_
#define	_DECORATION_H_
#include "main.h"

// マクロ定義
#define MAX_MAT			(16)	// マテリアルの最大数
#define MAX_DECORATION	(512)	// 飾りの最大数

// モデルの種類
typedef struct
{
	LPD3DXMESH			pMesh;					// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER		pBuffMat;				// マテリアルへのポインタ
	DWORD				dwNumMat;				// マテリアルの数
	LPDIRECT3DTEXTURE9	apTexture[MAX_MAT];		// テクスチャへの	ポインタ
	D3DXVECTOR3			vtxMin;					// ブロックの大きさ(最小)
	D3DXVECTOR3			vtxMax;					// ブロックの大きさ(最大)
}DecorationModel;

// モデルの数
typedef enum
{
	DECORATIONTYPE_A = 0,		// A
	DECORATIONTYPE_B,			// B
	DECORATIONTYPE_C,			// C
	DECORATIONTYPE_D,			// D
	DECORATIONTYPE_E,			// E
	DECORATIONTYPE_F,			// F
	DECORATIONTYPE_G,			// G
	DECORATIONTYPE_H,			// H
	DECORATIONTYPE_I,			// I
	DECORATIONTYPE_J,			// J
	DECORATIONTYPE_K,			// K
	DECORATIONTYPE_L,			// L
	DECORATIONTYPE_M,			// M
	DECORATIONTYPE_N,			// N
	DECORATIONTYPE_O,			// O
	DECORATIONTYPE_P,			// P
	DECORATIONTYPE_Q,			// Q
	DECORATIONTYPE_R,			// R
	DECORATIONTYPE_S,			// S
	DECORATIONTYPE_T,			// T
	DECORATIONTYPE_U,			// U
	DECORATIONTYPE_V,			// V
	DECORATIONTYPE_W,			// W
	DECORATIONTYPE_X,			// X
	DECORATIONTYPE_Y,			// Y
	DECORATIONTYPE_Z,			// Z
	DECORATIONTYPE_EXCLAMATION,	// !
	DECORATIONTYPE_QUESTION,	// ?
	DECORATIONTYPE_SPACE,		// 空白
	DECORATIONTYPE_VASE,		// 花瓶
	DECORATIONTYPE_CLOCK,		// 時計
	DECORATIONTYPE_CANDY,		// 飴
	DECORATIONTYPE_CANDYBOTTLE,	// 飴入りの瓶
	DECORATIONTYPE_COIN1,		// コイン[モデル共通]
	DECORATIONTYPE_REDKEY,		// redkey[モデル共通]
	DECORATIONTYPE_GREENKEY,	// greenkey[モデル共通]
	DECORATIONTYPE_CYANKEY,		// cyankey[モデル共通]
	DECORATIONTYPE_BOOK,		// 本[モデル共通]
	DECORATIONTYPE_MAX
}DECORATIONTYPE;

// モデルの構造体
typedef struct
{
	D3DXMATRIX		mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3		pos;		// ガラス戸の位置
	D3DXVECTOR3		rot;		// ガラス戸の向き
	DECORATIONTYPE	type;		// モデルの種類
	float			fSize;		// 大きさ
	bool			bUse;		// 使用状態
}Decoration;

// プロトタイプ宣言
void InitDecoration(void);
void UninitDecoration(void);
void UpdateDecoration(void);
void DrawDecoration(void);
bool CollisionDecoration(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax);
void SetDecoration(D3DXVECTOR3 pos, D3DXVECTOR3 rot, DECORATIONTYPE type);
void SetCredit(void);
Decoration* GetDecoration(void);
#endif
