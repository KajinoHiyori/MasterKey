//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[effect.h]
// 
//========================================================
#ifndef _EFFECT_H_
#define	_EFFECT_H_
#include "main.h"

// マクロ定義
#define MAX_EFFECT		(2048)	// エフェクトの最大数

// エフェクトの種類
typedef enum 
{
	EFFECTTYPE_NONE = 0,	// 何もしていない状態
	EFFECTTYPE_BULLET,		// 弾の軌跡
	EFFECTTYPE_EXPLOSION,	// 爆発(重力なし)
	EFFECTTYPE_GRAVITY,		// 爆発(重力あり)
	EFFECTTYPE_MOVING,		// 移動エフェクト
	EFFECTTYPE_CLEAR,		// ゲームクリア
	EFFECTTYPE_MAX
}EFFECTTYPE;

// テクスチャの種類
typedef enum
{
	EFFECTTEXTURE_SHADOW = 0,	// 影
	EFFECTTEXTURE_MOVING,		// 移動
	EFFECTTEXTURE_MAX
}EFFECTTEXTURE;

// エフェクトの構造体
typedef struct
{
	D3DXVECTOR3 pos;		// 位置
	D3DXVECTOR3 move;		// 移動量
	D3DXCOLOR col;			// 色
	EFFECTTYPE type;		// 種類
	EFFECTTEXTURE texture;	// テクスチャの種類
	D3DXMATRIX mtxWorld;	// ワールドマトリックス
	float fRotY;			// 移動方向
	float fSize;			// 大きさ
	int nLife;				// 寿命
	bool bUse;				// 使用状態
}Effect;

// プロトタイプ宣言
void InitEffect(void);
void UninitEffect(void);
void UpdateEffect(void);
void DrawEffect(void);
void SetEffect(D3DXVECTOR3 pos, D3DXVECTOR3 move, D3DXCOLOR col, EFFECTTYPE type, float fRotY, int nLife, float fSize);
Effect* GetEffect(void);

#endif
