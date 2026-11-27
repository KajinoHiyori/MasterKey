//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[block.h]
// 
//========================================================
#ifndef _BLOCK_H_
#define	_BLOCK_H_
#include "main.h"

// マクロ定義
#define MAX_MAT		(16)	// マテリアルの最大数
#define MAX_BLOCK	(256)	// 石の最大数
#define BOOK_000	(10)		// 基礎ブロックの番号

// モデルの種類
typedef struct
{
	LPD3DXMESH			pMesh;					// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER		pBuffMat;				// マテリアルへのポインタ
	DWORD				dwNumMat;				// マテリアルの数
	LPDIRECT3DTEXTURE9	apTexture[MAX_MAT];		// テクスチャへの	ポインタ
	D3DXVECTOR3			vtxMin;					// ブロックの大きさ(最小)
	D3DXVECTOR3			vtxMax;					// ブロックの大きさ(最大)
}BlockModel;

// モデルの数
typedef enum
{
	BLOCKTYPE_BOOK000 = RESET_DATA,		// 本[0]
	BLOCKTYPE_WALLBLACK0,				// 壁(すり抜け無し)
	BLOCKTYPE_WALLBLACK1,				// 壁(すり抜け無し)
	BLOCKTYPE_TOYORANGE,				// おもちゃのブロック
	BLOCKTYPE_TOYBLUE,					// おもちゃのブロック
	BLOCKTYPE_TOYYELLOW,				// おもちゃのブロック
	BLOCKTYPE_STICKYNOTE,				// 付箋
	BLOCKTYPE_GOAL,						// ゴールブロック
	BLOCKTYPE_MAX
}BLOCKTYPE;

// モデルの構造体
typedef struct
{
	D3DXMATRIX		mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3		pos;		// 石の位置
	D3DXVECTOR3		rot;		// 石の向き
	BLOCKTYPE		type;		// モデルの種類
	int				nIdxShadow;	// 影のインデックス
	float			fSize;		// 大きさ
	bool			bUse;		// 使用状態
}Block;

// プロトタイプ宣言
void InitBlock(void);
void UninitBlock(void);
void UpdateBlock(void);
void DrawBlock(void);
void SetBlock(D3DXVECTOR3 pos, D3DXVECTOR3 rot, BLOCKTYPE type);
bool CollisionBlock(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax);
float DistanceShadow(D3DXVECTOR3* pPos, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax);
Block* GetBlock(void);
BlockModel* GetBlockModel(void);
#endif
