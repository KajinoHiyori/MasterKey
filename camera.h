//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[camerara.h]
// 
//========================================================
#ifndef _CAMERA_H_
#define _CAMERA_H_
#include "main.h"

// カメラの構造体
typedef struct
{
	D3DXVECTOR3 posV;				// 視点
	D3DXVECTOR3 posR;				// 注視点
	D3DXVECTOR3 vecU;				// 上方向ベクトル
	D3DXVECTOR3 rot;				// 向き
	D3DXMATRIX	mtxProjection;		// プロジェクションマトリックス
	D3DXMATRIX	mtxView;			// ビューマトリックス
	D3DXVECTOR3 posVDest;			// 目的の視点
	D3DXVECTOR3 posRDest;			// 目的の注視点
	D3DXVECTOR3 rotDest;			// 目的の向き
	D3DXVECTOR3 posVDefault;		// 元々の視点
	D3DXVECTOR3 posRDefault;		// 元々の注視点
	float		fDistance;			// 視点注視点間の距離
	float		fDistanceDest;		// 視点注視点間の目的の距離
	float		fDistanceDefault;	// 元々の視点注視点間の距離
}Camera;

// プロトタイプ宣言
void InitCamera(void);
void UninitCamera(void);
void UpdateCamera(void);
void SetCamera(void);
Camera* GetCamera(void);
int GetCameraRoll(void);
void SetCameraRoll(int nCameraRoll);

#endif