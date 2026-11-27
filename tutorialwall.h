//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[tutorialwall.h]
// 
//========================================================
#ifndef _TUTORIALWALL_H_
#define	_TUTORIALWALL_H_
#include "main.h"

// マクロ定義
#define MAX_TUTORIALWALL	(4)	// 壁の最大数

// テクスチャの種類
typedef enum
{
	TUTORIALWALL_TYPE_CAMERA = RESET_DATA,	// カメラ
	TUTORIALWALL_TYPE_MOVE,					// 移動
	TUTORIALWALL_TYPE_KEY,					// カギ
	TUTORIALWALL_TYPE_PENWALL,				// ペンの壁
	TUTORIALWALL_TYPE_MAX
}TUTORIALWALL_TYPE;

// 壁の構造体
typedef struct
{
	D3DXMATRIX	mtxWorld;	// ワールドマトリックス
	D3DXVECTOR3	pos;		// 位置
	D3DXVECTOR3	rot;		// 向き
	TUTORIALWALL_TYPE type;	// テクスチャの種類
	bool bUse;				// 使用状態
}TutorialWall;

// プロトタイプ宣言
void InitTutorialWall(void);
void UninitTutorialWall(void);
void UpdateTutorialWall(void);
void DrawTutorialWall(void);
void SetTutorialWall(D3DXVECTOR3 pos, D3DXVECTOR3 rot, D3DXVECTOR3 nor, TUTORIALWALL_TYPE type);
TutorialWall* GetTutorialWall(void);
#endif
