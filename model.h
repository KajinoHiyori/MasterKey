//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[model.h]
// 
//========================================================
#ifndef _MODEL_H_
#define	_MODEL_H_
#include "main.h"

// マクロ定義
#define MAX_TEXTURE	(16)	// テクスチャの最大数
#define TESTMODEL	(2)		// 2モデルの場合
#define MAX_MODEL	(5)		// モデルの最大数
#define MAX_KEY		(16)	// キーの最大数

// モデルの構造体
typedef struct
{
	LPDIRECT3DTEXTURE9	apTexture[MAX_TEXTURE];	// テクスチャ
	LPD3DXMESH			pMesh;
	LPD3DXBUFFER		pBuffMat;
	DWORD				dwNumMat;
	int					nIdxModelParent;	// 親モデルのインデックス
	D3DXVECTOR3			pos;				// モデルの位置(オフセット)
	D3DXVECTOR3			rot;				// 向き
	D3DXMATRIX			mtxWorld;			// ワールドマトリックス
}Model;

// モーションの種類
typedef enum
{
	MOTIONTYPE_NEUTRAL = 0,	// 待機モーション[0]
	MOTIONTYPE_MOVE,		// 移動モーション[1]
	MOTIONTYPE_ACTION,		// アクションモーション[2]
	MOTIONTYPE_JUMP,		// ジャンプモーション[3]
	MOTIONTYPE_LANDING,		// 着地モーション[4]
	MOTIONTYPE_MAX
}MOTIONTYPE;

// キー要素の構造体
typedef struct
{
	float fPosX;	// 位置X...親からのオフセット
	float fPosY;	// 位置Y...親からのオフセット
	float fPosZ;	// 位置Z...親からのオフセット
	float fRotX;	// 向きX
	float fRotY;	// 向きY
	float fRotZ;	// 向きZ
}KEY;

// キー情報の構造体
typedef struct
{
	int nFrame;				// 再生フレーム(何フレームかけてモーションが遷移していくのか)
	KEY aKey[MAX_MODEL];	// 各パーツごとのキー要素
}KEY_INFO;

// モーション除法の構造体
typedef struct
{
	bool bLoop;					// ループするかどうか[0...ループなし / 1...ループあり]
	int nNumKey;				// キーの総数
	KEY_INFO aKeyInfo[MAX_KEY];	// キー情報
}MOTION_INFO;

#endif