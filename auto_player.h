//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[auto_player.h]
// 
//========================================================
#ifndef _AUTO_PLAYER_H_
#define	_AUTO_PLAYER_H_
#include "model.h"

// マクロ定義
#define MAX_MAT		(16)	// マテリアルの最大数

// モデルの構造体
typedef struct
{
	D3DXMATRIX	mtxWorld;						// ワールドマトリックス
	D3DXVECTOR3	pos;							// オートプレイヤーの位置
	D3DXVECTOR3	posOld;							// オートプレイヤーの1フレーム前の位置
	D3DXVECTOR3	move;							// オートプレイヤーの移動量
	D3DXVECTOR3	rot;							// オートプレイヤーの向き
	D3DXVECTOR3	rotDest;						// オートプレイヤーの目的の向き
	Model		aModel[MAX_MODEL];				// モデル[パーツ]
	D3DXVECTOR3 aOffSet[MAX_MODEL];				// モデルのオフセット[位置]を保存
	D3DXVECTOR3 aOffSetRot[MAX_MODEL];			// モデルのオフセット[角度]を保存
	int		nNumModel;							// モデル(パーツ)の総数
	int		nIdxShadow;							// 影のインデックス
	MOTION_INFO	aMotionInfo[MOTIONTYPE_MAX];	// 現在のモーション情報
	int			nNumMotion;						// 現在のモーションの総数
	MOTIONTYPE	motionType;						// 現在のモーションの種類
	bool		bLoopMotion;					// 現在のモーションのループを管理
	int			nNumKey;						// 現在のキーの総数
	int			nKey;							// 現在実行されているキーの番号
	int			nCounterMotion;					// 現在のモーションのカウンター
	bool		bFinishMotion;					// 現在のモーションが終了しているか
	bool		bBlendMotion;					// ブレンドモーションするかどうか
	MOTIONTYPE	motionTypeBlend;				// ブレンドモーションの種類
	bool		bLoopMotionBlend;				// ブレンドモーションのループを管理
	int			nNumKeyBlend;					// ブレンドモーションのキーの総数
	int			nKeyBlend;						// ブレンドモーションの実行されているキーの番号
	int			nCounterMotionBlend;			// ブレンドモーションのカウンター
	int			nFrameBlend;					// ブレンドフレーム数(何フレームかけてブレンドをするか)
	int			nCounterBlend;					// ブレンドカウンター(ブレンドフレームが何フレーム処理されているか)
}AutoPlayer;

// プロトタイプ宣言
void InitAutoPlayer(void);
void UninitAutoPlayer(void);
void UpdateAutoPlayer(void);
void DrawAutoPlayer(void);
AutoPlayer* GetAutoPlayer(void);
void InitAutoMotion(void);
void UpdateAutoMotion(void);
void SetAutoMotion(MOTIONTYPE type, bool bBlendMotion, int nFrameBlend);
void SetAutoPlayerOffset(void);

#endif