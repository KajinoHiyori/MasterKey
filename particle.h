//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[particle.h]
// 
//========================================================
#ifndef _PARTICLE_H_
#define	_PARTICLE_H_
#include "main.h"

// マクロ定義
#define MAX_PARTICLE	(256)	// パーティクル最大数
#define PLIFE_EXPLOSION	(5)		// 爆発の寿命[particle]

// パーティクルの種類
typedef enum
{
	PARTICLETYPE_NONE = 0,		// 何もしていない状態
	PARTICLETYPE_EXPLOSION,		// 爆発(重力なし)
	PARTICLETYPE_GRABITY,		// 重力あり
	PARTICLETYPE_COINS,			// コイン
	PARTICLETYPE_LANDING,		// 着地
	PARTICLETYPE_RUSH,			// ラッシュ
	PARTICLETYPE_MAX
}PARTICLETYPE;

// パーティクル構造体
typedef struct
{
	PARTICLETYPE type;	// 種類
	D3DXVECTOR3	pos;	// 発生位置
	D3DXCOLOR col;		// 色の設定
	int nLife;			// 発生時間
	bool bUse;			// 使用されているかどうか
}Particle;

// プロトタイプ宣言
void InitParticle(void);
void UninitParticle(void);
void UpdateParticle(void);
void DrawParticle(void);
void SetParticle(PARTICLETYPE type, D3DXVECTOR3 pos, D3DXCOLOR col, int nLife);
Particle *GetParticle(void);

#endif

