//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[penwall.h]
// 
//========================================================
#ifndef _PENWALL_H_
#define	_PENWALL_H_
#include "main.h"

// マクロ定義
#define MAX_MAT		(16)	// マテリアルの最大数
#define MAX_PENWALL	(256)	// 石の最大数

// モデルの種類
typedef struct
{
	LPD3DXMESH			pMesh;					// メッシュ(頂点情報)へのポインタ
	LPD3DXBUFFER		pBuffMat;				// マテリアルへのポインタ
	DWORD				dwNumMat;				// マテリアルの数
	LPDIRECT3DTEXTURE9	apTexture[MAX_MAT];		// テクスチャへの	ポインタ
	D3DXVECTOR3			vtxMin;					// ブロックの大きさ(最小)
	D3DXVECTOR3			vtxMax;					// ブロックの大きさ(最大)
}PenWallModel;

// モデルの数
typedef enum
{
	PENWALLTYPE_WALLRED0,				// 壁(赤鍵保持ですり抜け可)[2]
	PENWALLTYPE_WALLRED1,				// 壁(赤鍵保持ですり抜け可)[3]
	PENWALLTYPE_WALLGREEN0,				// 壁(緑鍵保持ですり抜け可)[4]
	PENWALLTYPE_WALLGREEN1,				// 壁(緑鍵保持ですり抜け可)[5]
	PENWALLTYPE_WALLCYAN0,				// 壁(水鍵保持ですり抜け可)[6]
	PENWALLTYPE_WALLCYAN1,				// 壁(水鍵保持ですり抜け可)[7]
	PENWALLTYPE_MAX
}PENWALLTYPE;

// モデルの構造体
typedef struct
{
	D3DXMATRIX		mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3		pos;		// 石の位置
	D3DXVECTOR3		rot;		// 石の向き
	PENWALLTYPE		type;		// モデルの種類
	int				nIdxShadow;	// 影のインデックス
	float			fSize;		// 大きさ
	bool			bUse;		// 使用状態
}PenWall;

// プロトタイプ宣言
void InitPenWall(void);
void UninitPenWall(void);
void UpdatePenWall(void);
void DrawPenWall(void);
void SetPenWall(D3DXVECTOR3 pos, D3DXVECTOR3 rot, PENWALLTYPE type);
bool CollisionPenWall(D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove, D3DXVECTOR3 vtxMin, D3DXVECTOR3 vtxMax);
PenWall* GetPenWall(void);
#endif
