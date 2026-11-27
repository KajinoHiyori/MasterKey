//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[goalmodel.h]
// 
//========================================================
#ifndef _GOALMODEL_H_
#define	_GOALMODEL_H_
#include "main.h"

// マクロ定義
#define MAX_TEXTURE		(16)	// テクスチャの最大数
#define MAX_GOALMODEL	(2)		// モデルの最大数
#define MAX_KEY			(16)	// キーの最大数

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
}GoalModel;

// モーションの種類
typedef enum
{
	GOALMOTION_TYPE_NEUTRAL = 0,	// 待機モーション[0]
	GOALMOTION_TYPE_ACTION,		// アクションモーション[2]
	GOALMOTION_TYPE_MAX
}GOALMOTION_TYPE;

// キー要素の構造体
typedef struct
{
	float fPosX;	// 位置X...親からのオフセット
	float fPosY;	// 位置Y...親からのオフセット
	float fPosZ;	// 位置Z...親からのオフセット
	float fRotX;	// 向きX
	float fRotY;	// 向きY
	float fRotZ;	// 向きZ
}GOALKEY;

// キー情報の構造体
typedef struct
{
	int nFrame;				// 再生フレーム(何フレームかけてモーションが遷移していくのか)
	GOALKEY aKey[MAX_GOALMODEL];	// 各パーツごとのキー要素
}GOALKEY_INFO;

// モーション除法の構造体
typedef struct
{
	bool bLoop;					// ループするかどうか[0...ループなし / 1...ループあり]
	int nNumKey;				// キーの総数
	GOALKEY_INFO aKeyInfo[MAX_KEY];	// キー情報
}GOALMOTION_INFO;

#endif