//========================================================
// 
// 3Dアクションゲーム_MASTER KEY[goal.h]
// 
//========================================================
#ifndef _GOAL_H_
#define	_GOAL_H_
#include "goalmodel.h"

// マクロ定義
#define MAX_MAT			(16)	// マテリアルの最大数
#define MAX_GOALMODEL	(2)		// モデルの最大数

// ゴール状態を管理
typedef enum
{
	GOALSTATE_NOTGOAL = 0,	// ゴールしていない状態
	GOALSTATE_GOAL,			// ゴール中
	GOALSTATE_GOALAFTER,	// ゴール済み
	GOALSTATE_END,			// ガラス戸崩壊済み
	GOALSTATE_MAX
}GOALSTATE;

// モデルの構造体
typedef struct
{
	D3DXMATRIX	mtxWorld;					// ワールドマトリックス
	D3DXVECTOR3	pos;						// ゴールの位置
	D3DXVECTOR3	posOld;						// ゴールの1フレーム前の位置
	D3DXVECTOR3	move;						// ゴールの移動量
	D3DXVECTOR3	rot;						// ゴールの向き
	D3DXVECTOR3	rotDest;					// ゴールの目的の向き
	GoalModel	aModel[MAX_GOALMODEL];		// モデル(パーツ)
	D3DXVECTOR3 aOffSet[MAX_GOALMODEL];		// モデルのオフセット[位置]を保存
	D3DXVECTOR3 aOffSetRot[MAX_GOALMODEL];	// モデルのオフセット[角度]を保存
	int		nNumModel;						// モデル(パーツ)の総数
	int		nIdxShadow;						// 影のインデックス
	bool	bDisp;							// 表示状態
	GOALSTATE		state;					// ゴール状態
	GOALMOTION_INFO	aMotionInfo[GOALMOTION_TYPE_MAX];	// 現在のモーション情報
	int				nNumMotion;							// 現在のモーションの総数
	GOALMOTION_TYPE	motionType;							// 現在のモーションの種類
	bool			bLoopMotion;						// 現在のモーションのループを管理
	int				nNumKey;							// 現在のキーの総数
	int				nKey;								// 現在実行されているキーの番号
	int				nCounterMotion;						// 現在のモーションのカウンター
	bool			bFinishMotion;						// 現在のモーションが終了しているか
	bool			bBlendMotion;						// ブレンドモーションするかどうか
	GOALMOTION_TYPE	motionTypeBlend;					// ブレンドモーションの種類
	bool			bLoopMotionBlend;					// ブレンドモーションのループを管理
	int				nNumKeyBlend;						// ブレンドモーションのキーの総数
	int				nKeyBlend;							// ブレンドモーションの実行されているキーの番号
	int				nCounterMotionBlend;				// ブレンドモーションのカウンター
	int				nFrameBlend;						// ブレンドフレーム数(何フレームかけてブレンドをするか)
	int				nCounterBlend;						// ブレンドカウンター(ブレンドフレームが何フレーム処理されているか)
}Goal;

// プロトタイプ宣言
void InitGoal(void);
void UninitGoal(void);
void UpdateGoal(void);
void DrawGoal(void);
Goal* GetGoal(void);
void InitGoalMotion(void);
void UpdateGoalMotion(void);
void SetGoalMotion(GOALMOTION_TYPE type, bool bBlendMotion, int nFrameBlend);
void SetGoal(D3DXVECTOR3 pos);

#endif